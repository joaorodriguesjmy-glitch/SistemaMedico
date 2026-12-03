#ifndef BANCODADOS_H
#define BANCODADOS_H

#include "../lib/sqlite3.h"
#include "Paciente.h"
#include "Prontuario.h"
#include <string>
#include <vector>

class BancoDados {
private:
    sqlite3* db;
    std::string caminhoBanco;

    void executarSQL(const std::string& sql);

public:
    BancoDados(const std::string& caminho);
    ~BancoDados();

    void inicializarTabelas();
    
    // Autenticação de médicos/operadores
    bool cadastrarUsuario(const std::string& login, const std::string& senha);
    bool autenticarUsuario(const std::string& login, const std::string& senha);

    // Operações de Pacientes e Prontuários
    bool inserirPaciente(const std::string& nome, const std::string& cpf, const std::string& dataNasc, const std::string& tipoSang);
    std::vector<Paciente> listarPacientes();
    bool excluirPaciente(int pacienteId);
    
    bool inserirProntuario(int pacienteId, const std::string& data, const std::string& diagnostico, const std::string& exames, double valor, bool pago);
    std::vector<Prontuario> buscarProntuariosPorPaciente(int pacienteId);
    bool registrarPagamento(int prontuarioId);
};

#endif