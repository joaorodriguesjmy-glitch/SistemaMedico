#include "../include/Prontuario.h"
#include <iostream>
#include <iomanip>

RegistroMedico::RegistroMedico(int id, int pacienteId, std::string data)
    : id(id), pacienteId(pacienteId), data(data) {}

Prontuario::Prontuario(int id, int pacienteId, std::string data, std::string diagnostico, std::string exames, double valor, bool pago)
    : RegistroMedico(id, pacienteId, data), diagnostico(diagnostico), examesLaboratoriais(exames), valorConsulta(valor), pago(pago) {}

std::string Prontuario::getDiagnostico() const { return diagnostico; }
std::string Prontuario::getExames() const { return examesLaboratoriais; }
double Prontuario::getValor() const { return valorConsulta; }
bool Prontuario::isPago() const { return pago; }

void Prontuario::exibirDetalhes() const {
    std::cout << "  [Registro #" << id << " - Data: " << data << "]\n"
              << "  Diagnostico: " << diagnostico << "\n"
              << "  Exames Lab.: " << examesLaboratoriais << "\n"
              << "  Faturamento: R$ " << std::fixed << std::setprecision(2) << valorConsulta 
              << " (" << (pago ? "PAGO" : "PENDENTE") << ")\n"
              << "  --------------------------------------------------\n";
}