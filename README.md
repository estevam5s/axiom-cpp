# Axiom++ - Linguagem de Programação

**Versão:** 1.1.0  
**Extensão:** `.axpp`

---

## Sumário

1. [Sobre a Linguagem](#sobre-a-linguagem)
2. [Instalação](#instalação)
3. [Criando um Projeto](#criando-um-projeto)
4. [Compilando](#compilando)
5. [Executando](#executando)
6. [Exemplo: Calculadora](#exemplo-calculadora)
7. [Estrutura de Diretórios](#estrutura-de-diretórios)
8. [Recursos da Linguagem](#recursos-da-linguagem)

---

## Sobre a Linguagem

Axiom++ é uma linguagem de programação de propósito geral, fortemente orientada a objetos, projetada para fornecer **performance de nível C++** com **segurança moderna**.

### Características Principais

- Sistema de contratos (requires/ensures)
- Anotações de complexidade Big-O
- Injeção de dependência nativa
- Modo safe/unsafe
- Programação funcional (map/filter/reduce)
- Concorrência com Actor Model
- Geração de binários nativos via LLVM

---

## Instalação

### Pré-requisitos

- **C++20** ou superior
- **LLVM 15+**
- **CMake 3.20+**
- **Rust** (para CLI)

### Compilando o Compilador

```bash
# 1. Entre no diretório do compilador
cd axiomc

# 2. Crie o diretório de build
mkdir build && cd build

# 3. Configure com CMake
cmake ..

# 4. Compile
make -j$(nproc)

# 5. Instale (opcional)
make install
```

### Compilando a CLI

```bash
# Entre no diretório da CLI
cd axiom

# Compile
cargo build --release

# Adicione ao PATH (opcional)
# export PATH="$PATH:$HOME/.cargo/bin"
```

---

## Criando um Projeto

### Usando a CLI

```bash
# Criar novo projeto
axiom new nome_do_projeto

# Criar com template específico
axiom new nome_do_projeto --template lib      # Biblioteca
axiom new nome_do_projeto --template app      # Aplicação
axiom new nome_do_projeto --template contract # Contrato
```

### Criando Manualmente

```bash
# Crie a estrutura de diretórios
mkdir -p meu_projeto/src
mkdir -p meu_projeto/tests

# Crie o arquivo axiom.json
cat > meu_projeto/axiom.json << 'EOF'
{
  "name": "meu-projeto",
  "version": "1.0.0",
  "edition": "2026",
  "targets": ["x86_64-apple-darwin"],
  "dependencies": {}
}
EOF

# Crie o arquivo principal
cat > meu_projeto/src/main.axpp << 'EOF'
module app;

import std.console.Console;

class App {
    pub fn main() -> void {
        Console.println("Hello, Axiom++!");
    }
}
EOF
```

---

## Compilando

### Build Padrão (Debug)

```bash
axiom build
# ou
axiomc arquivo.axpp
```

### Build Otimizado (Release)

```bash
axiom build --release
axiomc arquivo.axpp --release
```

### Níveis de Otimização

```bash
axiom build -O0          # Sem otimização
axiom build -O1           # Otimização básica
axiom build -O2           # Otimização padrão
axiom build -O3           # Otimização máxima
axiom build -Os           # Otimização de tamanho
```

### Outras Opções

```bash
# Saída personalizada
axiom build -o meu_binario

# Emitir código LLVM IR
axiom build --emit-llvm -o output.ll

# Emitir código C++ transpilado
axiom build --emit-cpp -o output.cpp

# Cross-compilation
axiom build --target x86_64-pc-linux-gnu
axiom build --target aarch64-apple-darwin
```

---

## Executando

### Compilar e Executar

```bash
axiom run arquivo.axpp
```

### Executar com Argumentos

```bash
axiom run arquivo.axpp -- arg1 arg2 arg3
```

---

## Exemplo: Calculadora

### Estrutura do Projeto

```
calculator/
├── axiom.json
└── calculator.axpp
```

### Código Fonte

O projeto da calculadora está localizado em:

```
examples/projects/calculator/calculator.axpp
```

### Compilando e Executando

```bash
# Entre no diretório do projeto
cd examples/projects/calculator

# Compile
axiom build calculator.axpp -o calculator

# Execute
./calculator
```

### Saída Esperada

```
========================================
     Welcome to Axiom++ Calculator!
========================================

Available operations:
  + - Addition
  - - Subtraction
  * - Multiplication
  / - Division
  ^ - Power
  % - Modulo

Running demo calculations...

10 + 5 = 15
10 - 5 = 5
10 * 5 = 50
10 / 5 = 2
10 ^ 2 = 100
10 % 5 = 0
7 + 3 = 10

Calculation History:
-------------------
10 + 5 = 15
10 - 5 = 5
10 * 5 = 50
10 / 5 = 2
10 ^ 2 = 100
10 % 5 = 0
7 + 3 = 10

========================================
     Thank you for using Axiom++!
========================================
```

---

## Estrutura de Diretórios

```
language/
├── axiom.json              # Manifesto do projeto
├── axiomc/                 # Compilador C++ + LLVM
│   ├── include/
│   ├── src/
│   └── CMakeLists.txt
├── axiom/                 # CLI em Rust
│   ├── src/
│   └── Cargo.toml
├── stdlib/                # Biblioteca padrão
│   ├── core/
│   └── collections/
├── examples/              # Exemplos
│   ├── hello_world.axpp
│   ├── contracts.axpp
│   ├── di_container.axpp
│   └── projects/
│       └── calculator/
│           ├── axiom.json
│           └── calculator.axpp
└── docs/
    └── whitepaper/
        └── AXIOM_WHITEPAPER.md
```

---

## Recursos da Linguagem

### Hello World

```axiom
module app;

import std.console.Console;

class App {
    pub fn main() -> void {
        Console.println("Hello, Axiom++ World!");
    }
}
```

### Classes e Interfaces

```axiom
interface Printable {
    fn to_string() -> String;
}

class Person implements Printable {
    name: String;
    age: u32;
    
    pub fn new(name: String, age: u32) -> Self {
        Self { name, age }
    }
    
    pub override fn to_string() -> String {
        "Person(" + self.name + ", " + self.age.to_string() + ")"
    }
}
```

### Contratos

```axiom
class Calculator {
    pub fn divide(a: f64, b: f64) -> f64
        requires b != 0.0
        ensures result != 0.0
    {
        a / b
    }
}
```

### Anotações de Complexidade

```axiom
class Sorter {
    @complexity(O(n log n))
    pub fn quicksort(arr: &mut Vec<i32>) -> void {
        // ...
    }
    
    @complexity(O(1))
    pub fn get_first(arr: &Vec<i32>) -> ?i32 {
        arr.get(0)
    }
}
```

### Programação Funcional

```axiom
fn functional_example() -> void {
    let numbers = Vec::from([1, 2, 3, 4, 5]);
    
    let sum = numbers
        .iter()
        .filter(|&x| x % 2 == 0)
        .map(|&x| x * x)
        .fold(0, |a, b| a + b);
}
```

### Injeção de Dependência

```axiom
interface Logger {
    fn log(message: String) -> void;
}

class UserService {
    @inject
    logger: &Logger;
    
    pub fn new(@inject logger: &Logger) -> Self {
        Self { logger }
    }
}
```

---

## Comandos da CLI

| Comando | Descrição |
|---------|-----------|
| `axiom new <nome>` | Criar novo projeto |
| `axiom build` | Compilar projeto |
| `axiom build --release` | Build otimizado |
| `axiom run` | Compilar e executar |
| `axiom test` | Executar testes |
| `axiom analyze` | Analisar código |
| `axiom fmt` | Formatar código |
| `axiom package` | Gerenciar pacotes |
| `axiom doc` | Gerar documentação |
| `axiom version` | Mostrar versão |

---

## Próximos Passos

1. Explore os exemplos em `examples/`
2. Leia o whitepaper em `docs/whitepaper/`
3. Experimente modificar a calculadora
4. Crie seu próprio projeto

---

**Axiom++** - A linguagem de programação do futuro.
