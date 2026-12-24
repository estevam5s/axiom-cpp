# Calculadora Axiom++

Projeto de exemplo demonstrando OOP em Axiom++.

---

## Sobre o Projeto

Este projeto demonstra os principais conceitos de Programação Orientada a Objetos (OOP) da linguagem Axiom++, incluindo:

- Interfaces
- Implementação de classes
- Herança de interfaces
- Contratos (requires/ensures)
- Coleções (Vec, Map)
- Tratamento de erros com Result

---

## Estrutura do Código

### Interface: Operation

```axiom
interface Operation {
    fn execute(a: f64, b: f64) -> f64;
    fn get_symbol() -> String;
    fn get_name() -> String;
}
```

Define o contrato para todas as operações matemáticas.

### Classes de Operação

Cada operação implementa a interface `Operation`:

| Classe | Operação | Símbolo |
|--------|----------|---------|
| `AddOperation` | Adição | `+` |
| `SubtractOperation` | Subtração | `-` |
| `MultiplyOperation` | Multiplicação | `*` |
| `DivideOperation` | Divisão | `/` |
| `PowerOperation` | Potenciação | `^` |
| `ModuloOperation` | Módulo | `%` |

### Classe Calculator

Gerencia as operações disponíveis e mantém histórico de cálculos:

```axiom
class Calculator {
    operations: Map<String, Operation>;
    history: Vec<CalculationRecord>;
    
    pub fn calculate(&mut self, a: f64, operator: String, b: f64) -> Result<f64, String>
}
```

### Classe CalculationRecord

Armazena cada operação realizada:

```axiom
class CalculationRecord {
    operand_a: f64;
    operator: String;
    operand_b: f64;
    result: f64;
}
```

---

## Como Compilar e Executar

### Pré-requisitos

- Python 3 (para compilador de referência)
- clang++ (compilador C++)

### Passo a Passo

```bash
# 1. Entre no diretório do projeto
cd examples/projects/calculator

# 2. Compile (transpila para C++ e depois para binário)
python3 ../../axiomc/axiomc.py calculator.axpp -o calculator.cpp
clang++ calculator.cpp -o calculator

# 3. Execute
./calculator
```

### Ou em um único comando:

```bash
cd examples/projects/calculator
python3 ../../axiomc/axiomc.py calculator.axpp -o calculator.cpp && clang++ calculator.cpp -o calculator && ./calculator
```

---

## Saída Esperada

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

## Adicionando Novas Operações

Para adicionar uma nova operação (ex: raiz quadrada):

```axiom
class SqrtOperation implements Operation {
    pub fn execute(a: f64, b: f64) -> f64 {
        a.sqrt()
    }
    
    pub fn get_symbol() -> String {
        "sqrt".to_string()
    }
    
    pub fn get_name() -> String {
        "Square Root".to_string()
    }
}
```

Depois registe no Calculator:

```axiom
self.operations.set("sqrt".to_string(), SqrtOperation::new());
```

---

## Arquivos do Projeto

```
calculator/
├── axiom.json          # Configuração do projeto
├── calculator.axpp    # Código fonte Axiom++
├── calculator.cpp     # Código C++ gerado (após compilação)
└── calculator         # Executável (após compilação)
```

---

## Conceitos OOP Demonstrados

| Conceito | Exemplo no Código |
|----------|-------------------|
| **Interface** | `Operation` define contrato |
| **Implementação** | `class AddOperation implements Operation` |
| **Encapsulamento** | Campos privados com getters |
| **Construtores** | `pub fn new() -> Self` |
| **Coleções** | `Map<String, Operation>`, `Vec<CalculationRecord>` |
| **Tratamento de Erros** | `Result<f64, String>` |
| **Contratos** | `requires b != 0.0` |
| **Genéricos** | `Map<String, Operation>` |

---

## Notas

- O compilador de referência (`axiomc.py`) transpila código Axiom++ para C++
- Para um compilador completo com LLVM, instale as dependências:
  - CMake
  - LLVM 15+

---

## Próximos Passos

1. Modifique o código para adicionar novas operações
2. Experimente adicionar validações com contratos
3. Crie uma versão interativa com entrada do usuário
4. Veja outros exemplos em `examples/`

---

**Axiom++** - Programação Orientada a Objetos moderna e segura.
