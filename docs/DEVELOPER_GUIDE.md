# Axiom++ - Guia do Desenvolvedor

**Versão:** 1.1.0  
**Última Atualização:** Fevereiro 2026

---

## Sumário

1. [Instalação do Compilador](#1-instalação-do-compilador)
2. [Compilando e Executando](#2-compilando-e-executando)
3. [Estrutura de Projetos](#3-estrutura-de-projetos)
4. [Executando os Exemplos](#4-executando-os-exemplos)
5. [Compilação Avançada](#5-compilação-avançada)
6. [Solução de Problemas](#6-solução-de-problemas)

---

## 1. Instalação do Compilador

### 1.1 Pré-requisitos

Antes de usar o compilador Axiom++, você precisa ter instalado:

- **Python 3.7+** - Para executar o compilador
- **Clang/G++** - Para compilar o código C++ gerado

Verifique a instalação:

```bash
python3 --version
clang++ --version
# ou
g++ --version
```

### 1.2 Baixando o Compilador

O compilador está localizado em:

```
language/axiomc/axiomc.py
```

Não é necessária instalação adicional. Você pode executar diretamente.

---

## 2. Compilando e Executando

### 2.1 Fluxo Básico de Compilação

O Axiom++ usa um processo de **transpilação**: primeiro converte o código `.axpp` para C++, depois compila para binário.

```
exemplo.axpp → (axiomc) → exemplo.cpp → (clang++) → programa
```

### 2.2 Compilando um Arquivo

**Passo 1:** Transpilar para C++

```bash
cd /caminho/para/language/axiomc
python3 axiomc.py ../examples/complete/ex01_hello_world.axpp -o /tmp/hello.cpp
```

**Passo 2:** Compilar para binário

```bash
clang++ /tmp/hello.cpp -o /tmp/hello
```

**Passo 3:** Executar

```bash
/tmp/hello
```

### 2.3 Compilação em Um Comando

Você pode combinar os passos em um único comando:

```bash
cd /caminho/para/language/axiomc && \
python3 axiomc.py ../examples/complete/ex01_hello_world.axpp -o /tmp/hello.cpp && \
clang++ /tmp/hello.cpp -o /tmp/hello && \
/tmp/hello
```

---

## 3. Estrutura de Projetos

### 3.1 Arquivo de Projeto (axiom.json)

Todo projeto Axiom++ deve ter um arquivo `axiom.json` na raiz:

```json
{
  "name": "meu-projeto",
  "version": "1.0.0",
  "edition": "2026",
  "targets": ["x86_64-apple-darwin"],
  "dependencies": {}
}
```

### 3.2 Estrutura de Diretórios

```
meu-projeto/
├── axiom.json
└── src/
    └── main.axpp
```

### 3.3 Criando um Novo Projeto

```bash
mkdir meu-projeto
mkdir meu-projeto/src

# Crie o arquivo axiom.json
cat > meu-projeto/axiom.json << 'EOF'
{
  "name": "meu-projeto",
  "version": "1.0.0",
  "edition": "2026"
}
EOF

# Crie o arquivo principal
cat > meu-projeto/src/main.axpp << 'EOF'
module app;

import std.console.Console;

class Main {
    pub fn main() -> void {
        Console.println("Hello from my project!");
    }
}
EOF
```

---

## 4. Executando os Exemplos

### 4.1 Lista de Exemplos Disponíveis

| # | Arquivo | Descrição |
|---|---------|-----------|
| 1 | ex01_hello_world.axpp | Hello World básico |
| 2 | ex02_variables.axpp | Variáveis e tipos |
| 3 | ex03_operators.axpp | Operadores aritméticos e lógicos |
| 4 | ex04_control_flow.axpp | If-else e Match |
| 5 | ex05_loops.axpp | For, While, Do-while |
| 6 | ex06_functions.axpp | Funções |
| 7 | ex07_closures.axpp | Closures |
| 8 | ex08_classes.axpp | Classes |
| 9 | ex09_inheritance.axpp | Herança |
| 10 | ex10_interfaces.axpp | Interfaces |
| 11 | ex11_generics.axpp | Genéricos |
| 12 | ex12_option_result.axpp | Option e Result |
| 13 | ex13_functional.axpp | Programação funcional |
| 14 | ex14_collections.axpp | Coleções |
| 15 | ex15_contracts.axpp | Contratos |
| 16 | ex16_actor_model.axpp | Actor Model |
| 17 | ex17_encapsulation.axpp | Encapsulamento |
| 18 | ex18_enums.axpp | Enums |
| 19 | ex19_algorithms.axpp | Algoritmos |
| 20 | ex20_comprehensive.axpp | Sistema e-commerce |

### 4.2 Executando um Exemplo Específico

Para executar qualquer exemplo, siga estes passos:

**Exemplo 1 - Hello World:**

```bash
cd /Users/estevamsouza/Documents/language/axiomc
python3 axiomc.py ../examples/complete/ex01_hello_world.axpp -o /tmp/ex01.cpp
clang++ /tmp/ex01.cpp -o /tmp/ex01
/tmp/ex01
```

**Exemplo 8 - Classes:**

```bash
python3 axiomc.py ../examples/complete/ex08_classes.axpp -o /tmp/ex08.cpp
clang++ /tmp/ex08.cpp -o /tmp/ex08
/tmp/ex08
```

**Exemplo 20 - Sistema Completo:**

```bash
python3 axiomc.py ../examples/complete/ex20_comprehensive.axpp -o /tmp/ex20.cpp
clang++ /tmp/ex20.cpp -o /tmp/ex20
/tmp/ex20
```

### 4.3 Script de Execução Rápida

Crie um script para facilitar a execução:

```bash
#!/bin/bash
# Arquivo: run_axiom.sh

if [ -z "$1" ]; then
    echo "Usage: ./run_axiom.sh <exemplo>"
    echo "Exemplo: ./run_axiom.sh ex01_hello_world"
    exit 1
fi

EXAMPLE=$1
AXIOMC_DIR="/Users/estevamsouza/Documents/language/axiomc"
EXAMPLES_DIR="/Users/estevamsouza/Documents/language/examples/complete"

echo "Compiling $EXAMPLE..."
python3 "$AXIOMC_DIR/axiomc.py" "$EXAMPLES_DIR/$EXAMPLE.axpp" -o "/tmp/$EXAMPLE.cpp"

if [ $? -eq 0 ]; then
    echo "Compiling to binary..."
    clang++ "/tmp/$EXAMPLE.cpp" -o "/tmp/$EXAMPLE"
    
    if [ $? -eq 0 ]; then
        echo "Running..."
        echo "================"
        "/tmp/$EXAMPLE"
    else
        echo "Error compiling C++ code"
    fi
else
    echo "Error transpiling Axiom++ code"
fi
```

Dê permissão de execução e use:

```bash
chmod +x run_axiom.sh
./run_axiom.sh ex01_hello_world
./run_axiom.sh ex08_classes
./run_axiom.sh ex20_comprehensive
```

---

## 5. Compilação Avançada

### 5.1 Opções do Compilador

```bash
python3 axiomc.py <arquivo.axpp> [opções]
```

| Opção | Descrição |
|-------|-----------|
| `-o <arquivo>` | Arquivo de saída C++ |
| `--test` | Executar suite de testes |

### 5.2 Níveis de Otimização

Ao compilar com clang++, você pode usar otimizações:

```bash
# Sem otimização (debug)
clang++ -O0 /tmp/ex01.cpp -o /tmp/ex01

# Otimização básica
clang++ -O1 /tmp/ex01.cpp -o /tmp/ex01

# Otimização padrão
clang++ -O2 /tmp/ex01.cpp -o /tmp/ex01

# Otimização máxima
clang++ -O3 /tmp/ex01.cpp -o /tmp/ex01

# Otimização de tamanho
clang++ -Os /tmp/ex01.cpp -o /tmp/ex01
```

### 5.3 Gerando Código Depurável

```bash
clang++ -g -O0 /tmp/ex01.cpp -o /tmp/ex01
```

### 5.4 Definindo Macros

```bash
clang++ -DDEBUG /tmp/ex01.cpp -o /tmp/ex01
```

---

## 6. Solução de Problemas

### 6.1 Erro: "python3: command not found"

**Problema:** Python não está instalado.

**Solução:** Instale o Python:
```bash
# macOS
brew install python3

# Linux
sudo apt install python3

# Windows
# Baixe em python.org
```

### 6.2 Erro: "clang++: command not found"

**Problema:** Clang não está instalado.

**Solução:** Instale o Clang:
```bash
# macOS
xcode-select --install

# Linux
sudo apt install clang
```

### 6.3 Erro de Permissão

**Problema:** Permissão negada ao executar.

**Solução:**
```bash
chmod +x axiomc.py
```

### 6.4 Erro de Arquivo Não Encontrado

**Problema:** Caminho do arquivo incorreto.

**Solução:** Verifique o caminho:
```bash
ls -la ../examples/complete/
```

### 6.5 Erro na Transpilação

Se o compilador AxIOM++ apresentar erros, o código pode ter:
- Sintaxe inválida para a versão atual
- Recursos não implementados

**Solução:** Use um dos exemplos testados como base.

---

## Exemplos Prontos para Executar

### Hello World
```bash
cd /Users/estevamsouza/Documents/language/axiomc && \
python3 axiomc.py ../examples/complete/ex01_hello_world.axpp -o /tmp/hello.cpp && \
clang++ /tmp/hello.cpp -o /tmp/hello && /tmp/hello
```

### Variáveis
```bash
cd /Users/estevamsouza/Documents/language/axiomc && \
python3 axiomc.py ../examples/complete/ex02_variables.axpp -o /tmp/vars.cpp && \
clang++ /tmp/vars.cpp -o /tmp/vars && /tmp/vars
```

### Classes
```bash
cd /Users/estevamsouza/Documents/language/axiomc && \
python3 axiomc.py ../examples/complete/ex08_classes.axpp -o /tmp/classes.cpp && \
clang++ /tmp/classes.cpp -o /tmp/classes && /tmp/classes
```

### Genéricos
```bash
cd /Users/estevamsouza/Documents/language/axiomc && \
python3 axiomc.py ../examples/complete/ex11_generics.axpp -o /tmp/generics.cpp && \
clang++ /tmp/generics.cpp -o /tmp/generics && /tmp/generics
```

---

*Documentação Axiom++ v1.1.0*
*Feito para desenvolvedores*
