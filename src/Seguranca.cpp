#include "../include/Seguranca.h"
#include <functional>
#include <sstream>
#include <iomanip>

const std::string Seguranca::CHAVE_CRIPTO = "ChaveMestraHospitalar2026#!";

std::string Seguranca::gerarHashSenha(const std::string& senha) {
    // Adiciona um "salt" fixo antes de gerar o hash
    std::string comSalt = senha + "SALT_MEDICO_99";
    std::hash<std::string> hasher;
    size_t hashValor = hasher(comSalt);
    
    std::stringstream ss;
    ss << std::hex << hashValor;
    return ss.str();
}

bool Seguranca::verificarSenha(const std::string& senhaDigitada, const std::string& hashArmazenado) {
    return gerarHashSenha(senhaDigitada) == hashArmazenado;
}

std::string Seguranca::criptografarDados(const std::string& textoPlano) {
    std::stringstream ss;
    for (size_t i = 0; i < textoPlano.length(); ++i) {
        char c = textoPlano[i] ^ CHAVE_CRIPTO[i % CHAVE_CRIPTO.length()];
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)(unsigned char)c;
    }
    return ss.str();
}

std::string Seguranca::descriptografarDados(const std::string& textoCifrado) {
    std::string textoPlano;
    for (size_t i = 0; i < textoCifrado.length(); i += 2) {
        std::string byteString = textoCifrado.substr(i, 2);
        char c = (char)strtol(byteString.c_str(), nullptr, 16);
        textoPlano += c ^ CHAVE_CRIPTO[(i / 2) % CHAVE_CRIPTO.length()];
    }
    return textoPlano;
}