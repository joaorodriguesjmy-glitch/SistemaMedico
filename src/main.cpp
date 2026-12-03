#include <iostream>
#include <limits>
#include "../include/BancoDados.h"

void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    BancoDados db("medicadb.db");
    db.inicializarTabelas();

    std::cout << "==========================================\n";
    std::cout << "   SISTEMA DE INFORMACAO MEDICA SEGURA    \n";
    std::cout << "==========================================\n";

    std::string login, senha;
    std::cout << "Login (padrao: admin): ";
    std::cin >> login;
    std::cout << "Senha (padrao: 1234): ";
    std::cin >> senha;

    if (!db.autenticarUsuario(login, senha)) {
        std::cout << "\n[ERRO] Credenciais invalidas. Acesso negado.\n";
        return 1;
    }

    std::cout << "\n[OK] Autenticado com sucesso!\n";

    int opcao = 0;
    while (opcao != 7) {
        std::cout << "\n--- MENU PRINCIPAL ---\n";
        std::cout << "1. Cadastrar Novo Paciente\n";
        std::cout << "2. Listar Pacientes\n";
        std::cout << "3. Adicionar Prontuario / Exame / Cobranca\n";
        std::cout << "4. Consultar Historico Clinico do Paciente\n";
        std::cout << "5. Confirmar Pagamento de Consulta\n";
        std::cout << "6. Excluir Paciente\n";
        std::cout << "7. Sair\n";
        std::cout << "Escolha uma opcao: ";
        std::cin >> opcao;
        limparBuffer();

        if (opcao == 1) {
            std::string nome, cpf, dataNasc, tipoSang;
            std::cout << "Nome completo: ";
            std::getline(std::cin, nome);
            std::cout << "CPF (sera criptografado no banco): ";
            std::getline(std::cin, cpf);
            std::cout << "Data de Nascimento (DD/MM/AAAA): ";
            std::getline(std::cin, dataNasc);
            std::cout << "Tipo Sanguineo: ";
            std::getline(std::cin, tipoSang);

            if (db.inserirPaciente(nome, cpf, dataNasc, tipoSang)) {
                std::cout << "Paciente cadastrado com seguranca!\n";
            }
        } 
        else if (opcao == 2) {
            auto pacientes = db.listarPacientes();
            std::cout << "\n--- LISTA DE PACIENTES ---\n";
            for (const auto& p : pacientes) {
                p.exibirResumo();
            }
        } 
        else if (opcao == 3) {
            int pacId;
            std::string data, diag, exames;
            double valor;
            char pagoChar;

            std::cout << "ID do Paciente: ";
            std::cin >> pacId;
            limparBuffer();
            std::cout << "Data do Atendimento (DD/MM/AAAA): ";
            std::getline(std::cin, data);
            std::cout << "Diagnostico Clinico (sera criptografado): ";
            std::getline(std::cin, diag);
            std::cout << "Resultados de Exames Laboratoriais (sera criptografado): ";
            std::getline(std::cin, exames);
            std::cout << "Valor da Consulta/Exames (R$): ";
            std::cin >> valor;
            std::cout << "Ja foi pago? (s/n): ";
            std::cin >> pagoChar;

            bool pago = (pagoChar == 's' || pagoChar == 'S');
            if (db.inserirProntuario(pacId, data, diag, exames, valor, pago)) {
                std::cout << "Prontuario salvo e criptografado com sucesso!\n";
            }
        } 
        else if (opcao == 4) {
            int pacId;
            std::cout << "Digite o ID do Paciente: ";
            std::cin >> pacId;

            auto prontuarios = db.buscarProntuariosPorPaciente(pacId);
            std::cout << "\n--- PRONTUARIOS DO PACIENTE #" << pacId << " ---\n";
            if (prontuarios.empty()) {
                std::cout << "Nenhum registro encontrado.\n";
            } else {
                for (const auto& pr : prontuarios) {
                    pr.exibirDetalhes();
                }
            }
        } 
        else if (opcao == 5) {
            int prontId;
            std::cout << "Digite o ID do Registro/Prontuario para dar baixa no pagamento: ";
            std::cin >> prontId;
            if (db.registrarPagamento(prontId)) {
                std::cout << "Pagamento confirmado no sistema!\n";
            }
        }
        else if (opcao == 6) {
            int pacId;
            char confirma;
            std::cout << "Digite o ID do Paciente para excluir: ";
            std::cin >> pacId;
            limparBuffer();
            std::cout << "Tem certeza? Isso tambem apagara os prontuarios desse paciente (s/n): ";
            std::cin >> confirma;

            if (confirma == 's' || confirma == 'S') {
                if (db.excluirPaciente(pacId)) {
                    std::cout << "Paciente removido do sistema.\n";
                }
            } else {
                std::cout << "Exclusao cancelada.\n";
            }
        }
    }

    std::cout << "Encerrando sistema...\n";
    return 0;
}

