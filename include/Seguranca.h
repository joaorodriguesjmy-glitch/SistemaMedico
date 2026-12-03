#ifndef SEGURANCA_H
#define SEGURANCA_H

#include <string>

class Seguranca {
private:
    static const std::string CHAVE_CRIPTO;

public:
    // Gera um hash simples para senhas e verifica autenticação
    static std::string gerarHashSenha(const std::string& senha);
    static bool verificarSenha(const std::string& senhaDigitada, const std::string& hashArmazenado);

    // Criptografia e descriptografia simétrica (XOR + Hex) para dados sensíveis (CPF, diagnósticos)
    static std::string criptografarDados(const std::string& textoPlano);
    static std::string descriptografarDados(const std::string& textoCifrado);
};

#endif