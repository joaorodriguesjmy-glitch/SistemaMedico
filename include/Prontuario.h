#ifndef PRONTUARIO_H
#define PRONTUARIO_H

#include <string>

// Classe base abstrata para permitir expansão (Exames, Consultas, Pagamentos)
class RegistroMedico {
protected:
    int id;
    int pacienteId;
    std::string data;

public:
    RegistroMedico(int id, int pacienteId, std::string data);
    virtual ~RegistroMedico() = default;
    virtual void exibirDetalhes() const = 0; // Polimorfismo
};

class Prontuario : public RegistroMedico {
private:
    std::string diagnostico;
    std::string examesLaboratoriais;
    double valorConsulta;
    bool pago;

public:
    Prontuario(int id, int pacienteId, std::string data, std::string diagnostico, std::string exames, double valor, bool pago);
    
    std::string getDiagnostico() const;
    std::string getExames() const;
    double getValor() const;
    bool isPago() const;

    void exibirDetalhes() const override;
};

#endif