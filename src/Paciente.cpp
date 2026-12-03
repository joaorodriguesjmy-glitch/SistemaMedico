#include "../include/Paciente.h"
#include <iostream>

Paciente::Paciente(int id, std::string nome, std::string cpf, std::string dataNascimento, std::string tipoSanguineo)
    : id(id), nome(nome), cpf(cpf), dataNascimento(dataNascimento), tipoSanguineo(tipoSanguineo) {}

int Paciente::getId() const { return id; }
std::string Paciente::getNome() const { return nome; }
std::string Paciente::getCpf() const { return cpf; }
std::string Paciente::getDataNascimento() const { return dataNascimento; }
std::string Paciente::getTipoSanguineo() const { return tipoSanguineo; }

void Paciente::exibirResumo() const {
    std::cout << "ID: " << id << " | Nome: " << nome 
              << " | CPF: " << cpf << " | Nasc: " << dataNascimento 
              << " | Tipo Sang.: " << tipoSanguineo << "\n";
}