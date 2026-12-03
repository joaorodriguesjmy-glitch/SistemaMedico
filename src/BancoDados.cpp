#include "../include/BancoDados.h"
#include "../include/Seguranca.h"
#include <iostream>

BancoDados::BancoDados(const std::string& caminho) : caminhoBanco(caminho), db(nullptr) {
    if (sqlite3_open(caminhoBanco.c_str(), &db) != SQLITE_OK) {
        std::cerr << "Erro ao abrir banco de dados: " << sqlite3_errmsg(db) << "\n";
    }
}

BancoDados::~BancoDados() {
    if (db) sqlite3_close(db);
}

void BancoDados::executarSQL(const std::string& sql) {
    char* mensagemErro = nullptr;
    if (sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &mensagemErro) != SQLITE_OK) {
        std::cerr << "Erro SQL: " << mensagemErro << "\n";
        sqlite3_free(mensagemErro);
    }
}

void BancoDados::inicializarTabelas() {
    std::string sqlUsuarios = 
        "CREATE TABLE IF NOT EXISTS usuarios ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "login TEXT UNIQUE NOT NULL, "
        "senha_hash TEXT NOT NULL);";

    std::string sqlPacientes = 
        "CREATE TABLE IF NOT EXISTS pacientes ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "nome TEXT NOT NULL, "
        "cpf_cripto TEXT NOT NULL, "
        "data_nasc TEXT NOT NULL, "
        "tipo_sanguineo TEXT NOT NULL);";

    std::string sqlProntuarios = 
        "CREATE TABLE IF NOT EXISTS prontuarios ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "paciente_id INTEGER NOT NULL, "
        "data TEXT NOT NULL, "
        "diagnostico_cripto TEXT NOT NULL, "
        "exames_cripto TEXT NOT NULL, "
        "valor REAL NOT NULL, "
        "pago INTEGER NOT NULL, "
        "FOREIGN KEY(paciente_id) REFERENCES pacientes(id));";

    executarSQL(sqlUsuarios);
    executarSQL(sqlPacientes);
    executarSQL(sqlProntuarios);

    // Cria um usuário padrão (admin / 1234) se não existir
    cadastrarUsuario("admin", "1234");
}

bool BancoDados::cadastrarUsuario(const std::string& login, const std::string& senha) {
    std::string hash = Seguranca::gerarHashSenha(senha);
    std::string sql = "INSERT OR IGNORE INTO usuarios (login, senha_hash) VALUES ('" + login + "', '" + hash + "');";
    executarSQL(sql);
    return true;
}

bool BancoDados::autenticarUsuario(const std::string& login, const std::string& senha) {
    std::string sql = "SELECT senha_hash FROM usuarios WHERE login = '" + login + "';";
    sqlite3_stmt* stmt;
    bool autenticado = false;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string hashBanco = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            autenticado = Seguranca::verificarSenha(senha, hashBanco);
        }
    }
    sqlite3_finalize(stmt);
    return autenticado;
}

bool BancoDados::inserirPaciente(const std::string& nome, const std::string& cpf, const std::string& dataNasc, const std::string& tipoSang) {
    std::string cpfCripto = Seguranca::criptografarDados(cpf);
    std::string sql = "INSERT INTO pacientes (nome, cpf_cripto, data_nasc, tipo_sanguineo) VALUES ('" +
                      nome + "', '" + cpfCripto + "', '" + dataNasc + "', '" + tipoSang + "');";
    executarSQL(sql);
    return true;
}

std::vector<Paciente> BancoDados::listarPacientes() {
    std::vector<Paciente> lista;
    std::string sql = "SELECT id, nome, cpf_cripto, data_nasc, tipo_sanguineo FROM pacientes;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            std::string nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            std::string cpfCripto = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string dataNasc = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            std::string tipoSang = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));

            // Descriptografa o CPF apenas na memória para exibição autorizada
            std::string cpfPlano = Seguranca::descriptografarDados(cpfCripto);
            lista.emplace_back(id, nome, cpfPlano, dataNasc, tipoSang);
        }
    }
    sqlite3_finalize(stmt);
    return lista;
}

bool BancoDados::inserirProntuario(int pacienteId, const std::string& data, const std::string& diagnostico, const std::string& exames, double valor, bool pago) {
    std::string diagCripto = Seguranca::criptografarDados(diagnostico);
    std::string examesCripto = Seguranca::criptografarDados(exames);
    std::string sql = "INSERT INTO prontuarios (paciente_id, data, diagnostico_cripto, exames_cripto, valor, pago) VALUES (" +
                      std::to_string(pacienteId) + ", '" + data + "', '" + diagCripto + "', '" + examesCripto + "', " +
                      std::to_string(valor) + ", " + (pago ? "1" : "0") + ");";
    executarSQL(sql);
    return true;
}

std::vector<Prontuario> BancoDados::buscarProntuariosPorPaciente(int pacienteId) {
    std::vector<Prontuario> lista;
    std::string sql = "SELECT id, data, diagnostico_cripto, exames_cripto, valor, pago FROM prontuarios WHERE paciente_id = " + std::to_string(pacienteId) + ";";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            std::string data = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            std::string diagCripto = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            std::string examesCripto = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            double valor = sqlite3_column_double(stmt, 4);
            bool pago = sqlite3_column_int(stmt, 5) == 1;

            lista.emplace_back(id, pacienteId, data, 
                               Seguranca::descriptografarDados(diagCripto), 
                               Seguranca::descriptografarDados(examesCripto), 
                               valor, pago);
        }
    }
    sqlite3_finalize(stmt);
    return lista;
}

bool BancoDados::registrarPagamento(int prontuarioId) {
    std::string sql = "UPDATE prontuarios SET pago = 1 WHERE id = " + std::to_string(prontuarioId) + ";";
    executarSQL(sql);
    return true;
}

bool BancoDados::excluirPaciente(int pacienteId) {
    std::string sqlProntuarios = "DELETE FROM prontuarios WHERE paciente_id = " + std::to_string(pacienteId) + ";";
    std::string sqlPaciente = "DELETE FROM pacientes WHERE id = " + std::to_string(pacienteId) + ";";

    executarSQL(sqlProntuarios);
    executarSQL(sqlPaciente);
    return true;
}