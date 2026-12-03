#ifndef PACIENTE_H
#define PACIENTE_H

#include <string>

class Paciente {
private:
    int id;
    std::string nome;
    std::string cpf;
    std::string dataNascimento;
    std::string tipoSanguineo;

public:
    Paciente(int id, std::string nome, std::string cpf, std::string dataNascimento, std::string tipoSanguineo);
    
    // Getters
    int getId() const;
    std::string getNome() const;
    std::string getCpf() const;
    std::string getDataNascimento() const;
    std::string getTipoSanguineo() const;

    void exibirResumo() const;
};

#endif