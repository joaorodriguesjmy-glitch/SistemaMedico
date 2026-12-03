# Sistema de Informação Médica Segura (C++)

Sistema de linha de comando desenvolvido em **C++17** para gerenciamento de pacientes, prontuários clínicos, resultados de exames laboratoriais e controle financeiro de atendimentos.

O projeto foi arquitetado seguindo os princípios da **Programação Orientada a Objetos (POO)**, utilizando **SQLite3** como Sistema de Gerenciamento de Banco de Dados (SGBD) embutido e aplicando camadas de **autenticação e criptografia** para proteger dados médicos sensíveis.

## Tecnologias e Conceitos Aplicados

* **Linguagem:** C++ (Padrão C++17)

* **Programação Orientada a Objetos (POO):**

  * **Encapsulamento:** Proteção dos atributos das entidades (`Paciente`, `Prontuario`, `Seguranca`, `BancoDados`).

  * **Herança e Polimorfismo:** Uso da classe base abstrata `RegistroMedico` para permitir fácil expansão futura do sistema (ex.: módulos de internação, receitas médicas ou agendamentos).

* **Segurança da Informação:**

  * **Autenticação:** Senhas de operadores/médicos armazenadas no banco com aplicação de *salt* e geração de *hash* (nunca em texto plano).

  * **Criptografia de Dados Sensíveis:** Informações críticas (CPF, diagnósticos clínicos e resultados de exames laboratoriais) são criptografadas antes da persistência no banco de dados e descriptografadas apenas em memória durante consultas autorizadas.

* **Banco de Dados (SGBD):** SQLite3 integrado diretamente via código-fonte (`amalgamation`), utilizando chaves primárias e estrangeiras (`FOREIGN KEY`) para integridade relacional.

## Estrutura do Projeto

```text
SistemaMedico/
├── include/               # Arquivos de cabeçalho (.h)
│   ├── BancoDados.h       # Interface de conexão e queries SQL
│   ├── Paciente.h         # Modelo de dados demográficos do paciente
│   ├── Prontuario.h       # Classe base abstrata e modelo de prontuário/faturamento
│   └── Seguranca.h        # Métodos de hashing e criptografia simétrica
├── src/                   # Implementações (.cpp)
│   ├── BancoDados.cpp
│   ├── Paciente.cpp
│   ├── Prontuario.cpp
│   ├── Seguranca.cpp
│   └── main.cpp           # Menu interativo e fluxo principal
├── lib/                   # Biblioteca do SGBD SQLite3
│   ├── sqlite3.c
│   └── sqlite3.h
├── medicadb.db            # Arquivo do banco de dados (gerado na primeira execução)
└── README.md              # Documentação do projeto
```

## Pré-requisitos e Instalação

Para compilar e executar o projeto localmente, você precisará de:

1. **Compilador C/C++ (GCC / G++):**

   * **Windows:** Recomenda-se o **MinGW-w64** via [MSYS2](https://www.msys2.org/) (com a pasta `bin`, ex: `C:\msys64\ucrt64\bin`, adicionada ao `PATH` do sistema).

   * **Linux (Ubuntu/Debian):** Instale via terminal com `sudo apt install build-essential`.

2. **Código-fonte do SQLite3:**

   * Caso os arquivos `sqlite3.c` e `sqlite3.h` não estejam na pasta `lib/`, baixe o pacote **sqlite-amalgamation** na [página oficial de downloads do SQLite](https://www.sqlite.org/download.html) e extraia ambos os arquivos para dentro de `lib/`.

## Como Compilar e Executar

Abra o terminal na pasta raiz do projeto (`SistemaMedico/`) e execute os comandos abaixo:

### 1. Compilar o módulo do banco de dados (SQLite)

```bash
gcc -c lib/sqlite3.c -o lib/sqlite3.o
```

### 2. Compilar o sistema em C++

* **No Windows (PowerShell / CMD):**

  ```powershell
  g++ -std=c++17 src/*.cpp lib/sqlite3.o -Iinclude -Ilib -o SistemaMedico
  ```

* **No Linux / macOS:**

  ```bash
  g++ -std=c++17 src/*.cpp lib/sqlite3.o -Iinclude -Ilib -o SistemaMedico -lpthread -ldl
  ```

### 3. Executar o programa

* **No Windows:**

  ```powershell
  .\SistemaMedico.exe
  ```

* **No Linux / macOS:**

  ```bash
  ./SistemaMedico
  ```

## Acesso Inicial e Funcionalidades

Na primeira execução, o sistema criará automaticamente o arquivo `medicadb.db`, estruturará as tabelas relacionais e registrará um usuário administrador padrão:

* **Login:** `admin`

* **Senha:** `1234`

### Menu de Operações:

1. **Cadastrar Novo Paciente:** Registra dados demográficos e criptografa o CPF antes de salvar no banco.

2. **Listar Pacientes:** Exibe todos os pacientes cadastrados com descriptografia em tempo de execução.

3. **Adicionar Prontuário / Exame / Cobrança:** Vincula diagnósticos, resultados laboratoriais (ambos criptografados) e valores de consulta a um paciente.

4. **Consultar Histórico Clínico:** Lista todos os prontuários e status financeiros de um paciente específico.

5. **Confirmar Pagamento de Consulta:** Atualiza o status financeiro de um atendimento pendente para `PAGO`.

## Possibilidades de Expansão

Graças à arquitetura modular e à classe abstrata `RegistroMedico`, o sistema pode ser facilmente expandido para incluir:

* **Novos tipos de registros:** Criação de classes derivadas como `ReceitaMedica`, `Internacao` ou `Agendamento`.

* **Níveis de acesso (RBAC):** Diferenciação de permissões entre médicos (acesso completo ao prontuário) e recepcionistas (acesso apenas a cadastro e pagamentos).

* **Prepared Statements:** Migração completa das consultas de inserção para `sqlite3_prepare_v2` com *bind* de parâmetros para proteção extra contra SQL Injection.