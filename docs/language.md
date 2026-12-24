# Axiom++ — Documentação Oficial da Linguagem

**Versão:** 1.0  
**Última Atualização:** Fevereiro 2026  
**Linguagem:** Português Brasileiro

---

## Sumário

1. [Introdução](#1-introdução)
2. [Primeiros Passos](#2-primeiros-passos)
3. [Sintaxe Básica](#3-sintaxe-básica)
4. [Sistema de Tipos](#4-sistema-de-tipos)
5. [Programação Orientada a Objetos](#5-programação-orientada-a-objetos)
6. [Interfaces e Contratos](#6-interfaces-e-contratos)
7. [Genéricos](#7-genéricos)
8. [Gestão de Memória](#8-gestão-de-memória)
9. [Concorrência](#9-concorrência)
10. [Programação Funcional](#10-programação-funcional)
11. [Módulos e Imports](#11-módulos-e-imports)
12. [Tratamento de Erros](#12-tratamento-de-erros)
13. [Anotações e Contratos Formais](#13-anotações-e-contratos-formais)
14. [Injeção de Dependência](#14-injeção-de-dependência)
15. [Biblioteca Padrão](#15-biblioteca-padrão)
16. [Boas Práticas](#16-boas-práticas)
17. [Exemplos Avançados](#17-exemplos-avançados)
18. [Referência Rápida](#18-referência-rápida)

---

## 1. Introdução

### 1.1 O que é Axiom++?

Axiom++ é uma linguagem de programação de propósito geral, fortemente orientada a objetos, projetada para fornecer performance de nível C++ com as garantias de segurança de linguagens modernas. Desenvolvida para resolver problemas fundamentais na engenharia de software moderna, Axiom++ combina o melhor de dois mundos: controle de baixo nível e abstrações de alto nível.

A linguagem foi criada com uma filosofia clara: **fornecer poderio suficiente para sistemas de baixo nível enquanto mantém produtividade e segurança em aplicações de alto nível**.

### 1.2 Objetivos de Design

Axiom++ foi projetada com cinco pilares fundamentais:

| Pilar | Descrição |
|-------|-----------|
| **Performance Zero-Cost** | Abstrações não impõem overhead; o compilador elimina código desnecessário |
| **Segurança com Controle** | Modo `safe` garante segurança total; `unsafe` permite controle fino |
| **Contratos como Primeira Classe** | Pré-condições, pós-condições e invariantes são parte da linguagem |
| **Design Orientado a Objetos Formal** | SOLID é implementado nativamente |
| **Previsibilidade Algorítmica** | Anotações Big-O permitem análise estática de performance |

### 1.3 Por que usar Axiom++?

#### Comparativo de Features

| Característica | Axiom++ | C++ | Rust | Go |
|----------------|---------|-----|------|-----|
| Sistema de contratos nativo | ✅ | ❌ | ❌ | ❌ |
| Anotações Big-O | ✅ | ❌ | ❌ | ❌ |
| DI nativa (@inject) | ✅ | ❌ | ❌ | Parcial |
| Modo safe/unsafe | ✅ | ❌ | ✅ | ❌ |
| Genéricos | ✅ | ✅ | ✅ | Limitado |
| Herança múltipla | ✅ | ✅ | ❌ | ❌ |
| Actor model nativo | ✅ | ❌ | ✅ | ✅ |
| Compilação LLVM | ✅ | ✅ | ✅ | ❌ |

### 1.4 Ecossistema

```
┌─────────────────────────────────────────────────────────────┐
│                    AXIOM++ ECOSSISTEMA                      │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌─────────────┐    ┌─────────────┐    ┌─────────────┐   │
│  │   axiom     │    │   axiomc    │    │    axpkg    │   │
│  │    CLI      │    │  Compilador │    │   Package   │   │
│  │  (Rust)     │    │   (C++)     │    │   Manager   │   │
│  └─────────────┘    └─────────────┘    └─────────────┘   │
│                                                             │
│  ┌─────────────┐    ┌─────────────┐    ┌─────────────┐   │
│  │   stdlib    │    │   std.io    │    │  std.conc   │   │
│  │   Core      │    │    I/O      │    │Concurrency  │   │
│  └─────────────┘    └─────────────┘    └─────────────┘   │
│                                                             │
│  ┌─────────────────────────────────────────────────────┐  │
│  │              LLVM Backend                            │  │
│  │   x86_64 │ ARM64 │ WebAssembly │ Embedded           │  │
│  └─────────────────────────────────────────────────────┘  │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

## 2. Primeiros Passos

### 2.1 Instalação

#### Usando o Compilador de Referência

O compilador de referência em Python está disponível em `axiomc/axiomc.py`:

```bash
# Clonar ou copiar o projeto
cd axiomc

# Tornar executável
chmod +x axiomc.py

# Compilar um arquivo
python3 axiomc.py arquivo.axpp -o output.cpp
```

#### Instalação Completa (requer LLVM)

```bash
# macOS
brew install cmake llvm

# Linux
apt install cmake llvm-dev

# Build
cd axiomc
mkdir build && cd build
cmake ..
make
make install
```

### 2.2 Primeiro Programa

Crie um arquivo chamado `hello.axpp`:

```axiom
module hello;

import std.console.Console;

class HelloWorld {
    pub fn main() -> void {
        Console.println("Hello, Axiom++ World!");
    }
}
```

Compile e execute:

```bash
python3 axiomc.py hello.axpp -o hello.cpp
clang++ hello.cpp -o hello
./hello
```

**Saída:**
```
Hello, Axiom++ World!
```

### 2.3 Estrutura de um Programa

```
┌─────────────────────────────────────────────────────────────┐
│              ESTRUTURA DE UM PROGRAMA AXIOM++              │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  module nome_do_modulo;      // Declaração do módulo       │
│                                                             │
│  import std.io;             // Imports (opcionais)         │
│  import outro_modulo;                                    │
│                                                             │
│  // Declarações globais (opcionais)                       │
│  const PI = 3.14159;                                      │
│                                                             │
│  // Classes, interfaces, funções                            │
│  class MinhaClasse {                                       │
│      // membros...                                         │
│  }                                                         │
│                                                             │
│  interface MinhaInterface {                                │
│      // métodos...                                         │
│  }                                                         │
│                                                             │
│  // Ponto de entrada                                       │
│  class Main {                                              │
│      pub fn main() -> void {                              │
│          // código principal                               │
│      }                                                    │
│  }                                                         │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

## 3. Sintaxe Básica

### 3.1 Comentários

Axiom++ suporta comentários de linha única e múltiplas linhas:

```axiom
// Comentário de linha única

/*
 * Comentário
 * de múltiplas
 * linhas
 */

/**
 * Docstring
 * Para documentação
 */
```

### 3.2 Identificadores

Identificadores em Axiom++:

- Devem começar com letra ou `_`
- Podem conter letras, números e `_`
- São case-sensitive
- Não podem ser palavras reservadas

```axiom
let nome = "Axiom";
let _privado = 1;
let camelCase = 2;
let snake_case = 3;
let UPPER_CASE = 4;
```

### 3.3 Palavras Reservadas

Axiom++ possui palavras reservadas exclusivas que não conflitam com C++:

```
// Controle de Fluxo
if, else, when, match, for, while, do, switch, case, break, continue, return, yield

// OOP
class, interface, impl, extends, implements
public, private, protected, final, override, virtual, abstract
static, this, super, new, delete, self

// Módulos
module, export, import, as, from, pub, use

// Tipos
type, enum, struct, trait, where
is, as, cast, typeof, sizeof, instanceof
null, nil, void, never, any

// Memória
safe, unsafe, mut, ref, move, copy, borrow, own
raw, pin, alloc, dealloc, drop, clone, default

// Concorrência
task, actor, spawn, await, async, sync
mutex, channel, send, receive, select, lock, unlock, thread

// Contratos
requires, ensures, invariant
pre, post, contract, assert, assume, proof

// Anotações
@complexity, @time, @space, @inline, @noinline

// Funcional
map, filter, reduce, fold, flatmap, compose, pipe
```

### 3.4 Variáveis e Constantes

```axiom
// Imutável por padrão
let x = 5;
let nome = "Axiom";

// Mutável
let mut idade = 25;
idade = 26;

// Com tipo explícito
let contador: i32 = 0;
let preco: f64 = 19.99;

// Constante (compile-time)
const MAX_SIZE = 1000;
const PI = 3.14159265359;

// Enum como tipo
enum Status { Pending, Running, Completed, Failed }
let status = Status.Running;
```

### 3.5 Operadores

#### Aritméticos

```axiom
let a = 10 + 5;    // Soma: 15
let b = 10 - 5;    // Subtração: 5
let c = 10 * 5;    // Multiplicação: 50
let d = 10 / 5;    // Divisão: 2
let e = 10 % 3;    // Módulo: 1
let f = 2 ^ 8;     // Potência: 256
```

#### Relacionais

```axiom
let r1 = 5 == 5;   // Igual: true
let r2 = 5 != 3;    // Diferente: true
let r3 = 5 < 10;    // Menor: true
let r4 = 5 > 3;     // Maior: true
let r5 = 5 <= 5;    // Menor ou igual: true
let r6 = 5 >= 4;    // Maior ou igual: true
```

#### Lógicos

```axiom
let l1 = true and false;  // AND: false
let l2 = true or false;   // OR: true
let l3 = not true;        // NOT: false
```

#### Bitwise

```axiom
let b1 = 5 & 3;    // AND: 1
let b2 = 5 | 3;    // OR: 7
let b3 = 5 ^ 3;    // XOR: 6
let b4 = 5 << 2;   // LSHIFT: 20
let b5 = 5 >> 2;   // RSHIFT: 1
let b6 = ~5;        // NOT: -6
```

#### Atribuição Composta

```axiom
let mut x = 10;
x += 5;    // x = 15
x -= 3;    // x = 12
x *= 2;    // x = 24
x /= 4;    // x = 6
x %= 5;    // x = 1
```

### 3.6 Estruturas de Controle

#### If-Else

```axiom
let nota = 85;

if nota >= 90 {
    Console.println("A");
} else if nota >= 80 {
    Console.println("B");
} else if nota >= 70 {
    Console.println("C");
} else if nota >= 60 {
    Console.println("D");
} else {
    Console.println("F");
}
```

#### When (Match)

```axiom
let dia = 3;

match dia {
    1 => Console.println("Domingo"),
    2 => Console.println("Segunda"),
    3 => Console.println("Terça"),
    4 => Console.println("Quarta"),
    5 => Console.println("Quinta"),
    6 => Console.println("Sexta"),
    7 => Console.println("Sábado"),
    _ => Console.println("Inválido"),
}
```

#### For Loop

```axiom
// Range simples
for i in 0..10 {
    Console.println(i.to_string());
}

// Com range específico
for i in 1..=5 {
    Console.println(i.to_string());
}

// Iterando coleção
let numeros = [1, 2, 3, 4, 5];
for num in numeros {
    Console.println(num.to_string());
}
```

#### While

```axiom
let mut contador = 0;

while contador < 5 {
    Console.println(contador.to_string());
    contador += 1;
}

// Do-while (executa pelo menos uma vez)
let mut input: String;
do {
    input = Console.read_line().unwrap_or("".to_string());
} while input.len() == 0;
```

#### Match Expression

```axiom
let resultado = match get_status() {
    Status::Success => "Operação bem-sucedida",
    Status::Error => "Erro occurred",
    Status::Pending => "Aguardando...",
};
```

---

## 4. Sistema de Tipos

### 4.1 Visão Geral

Axiom++ implementa **tipagem forte estática** com inferência de tipos. Todos os tipos são verificados em tempo de compilação, eliminando erros de tipo em runtime.

```
┌─────────────────────────────────────────────────────────────┐
│              HIERARQUIA DE TIPOS AXIOM++                   │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│                        any                                  │
│                          │                                 │
│              ┌───────────┴───────────┐                     │
│           primitive              compound                   │
│              │                        │                     │
│     ┌────────┼────────┐      ┌────────┼────────┐           │
│     │        │        │      │        │        │           │
│   bool   numeric     string  class   interface  enum      │
│           │                   │        │        │           │
│     ┌─────┼─────┐       ┌───┴──┐   trait    struct        │
│     │     │     │       │      │                        │
│   i32  f64   char   String  Array  Slice  Vec  Map       │
│   i64                                                        │
│   u32                                                        │
│   ...                                                        │
│                                                             │
│              ┌──────────┴──────────┐                       │
│           Option<T>          Result<T, E>                  │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### 4.2 Tipos Primitivos

#### Inteiros

| Tipo | Tamanho | Range |
|------|---------|-------|
| `i8` | 8 bits | -128 a 127 |
| `i16` | 16 bits | -32,768 a 32,767 |
| `i32` | 32 bits | -2,147,483,648 a 2,147,483,647 |
| `i64` | 64 bits | ±9.2 × 10¹⁸ |
| `i128` | 128 bits | ±1.7 × 10³⁸ |
| `isize` | ponteiro | depends on platform |
| `u8` | 8 bits | 0 a 255 |
| `u16` | 16 bits | 0 a 65,535 |
| `u32` | 32 bits | 0 a 4,294,967,295 |
| `u64` | 64 bits | 0 a 1.8 × 10¹⁹ |
| `u128` | 128 bits | 0 a 3.4 × 10³⁸ |
| `usize` | ponteiro | depends on platform |

#### Ponto Flutuante

```axiom
let pi: f32 = 3.14;
let e: f64 = 2.718281828459045;
```

#### Booleanos

```axiom
let ativo: bool = true;
let concluido: bool = false;
```

#### Caracteres

```axiom
let letra: char = 'A';
let emoji: char = '😀';
```

### 4.3 Tipos Compostos

#### Arrays (Tamanho Fixo)

```axiom
let numeros: [i32; 5] = [1, 2, 3, 4, 5];
let matriz: [[f64; 3]; 3] = [
    [1.0, 0.0, 0.0],
    [0.0, 1.0, 0.0],
    [0.0, 0.0, 1.0]
];
```

#### Slices (Vista de Array)

```axiom
let array = [1, 2, 3, 4, 5];
let slice: []i32 = &array[1..4];  // [2, 3, 4]
```

#### Tuplas

```axiom
let ponto: (f64, f64) = (10.5, 20.5);
let (x, y) = ponto;

let triplet: (i32, String, bool) = (42, "teste", true);
```

### 4.4 Option e Result

#### Option<T> — Tratamento de Nulos

```axiom
// Option pode ser Some(T) ou None
let opt: ?i32 = Some(42);
let vazio: ?String = None;

// Usando match
match opt {
    Some(valor) => Console.println(valor.to_string()),
    None => Console.println("Sem valor"),
}

// Métodos úteis
let x = opt.unwrap_or(0);        // Retorna valor ou padrão
let y = opt.is_some();             // true
let z = opt.is_none();             // false

// Map transforma o valor interno
let dobrado = opt.map(|v| v * 2);  // Some(84)
```

#### Result<T, E> — Tratamento de Erros

```axiom
// Result pode ser Ok(T) ou Err(E)
let ok: Result<i32, String> = Ok(42);
let erro: Result<i32, String> = Err("Erro occurred");

// Usando match
match ok {
    Ok(valor) => Console.println(valor.to_string()),
    Err(e) => Console.println("Erro: " + e),
}

// Métodos úteis
let x = ok.unwrap_or(0);
let y = ok.map(|v| v * 2);       // Ok(84)
let z = ok.map_err(|e| e.to_string());

// Encadeamento
let resultado = do_something()
    .and_then(|v| Ok(v * 2))
    .or_else(|_| Ok(0));
```

### 4.5 Inferência de Tipos

```axiom
// Tipo inferido automaticamente
let x = 10;           // i32
let y = 3.14;         // f64
let z = "hello";      // String
let w = true;         // bool

// Inferência em funções
fn identidade<T>(x: T) -> T {  // T inferido do argumento
    x
}

let a = identidade(42);      // i32
let b = identidade("test");  // String
```

### 4.6 Conversão de Tipos

```axiom
// Cast explícito
let i: i32 = 42;
let f: f64 = i as f64;
let c: char = i as char;

// Parsing
let s = "42";
let n = s.parse::<i32>().unwrap_or(0);

// ToString
let num = 42;
let str = num.to_string();
```

---

## 5. Programação Orientada a Objetos

### 5.1 Classes

Classes são a unidade fundamental de organização de código em Axiom++:

```axiom
class Pessoa {
    // Campos (propriedades)
    nome: String;
    idade: u32;
    email: String;
    
    // Construtor
    pub fn new(nome: String, idade: u32, email: String) -> Self
        requires nome.len() > 0
        requires idade < 150
        requires email.contains("@")
        ensures self.nome == nome
        ensures self.idade == idade
    {
        Self { nome, idade, email }
    }
    
    // Método de instância
    pub fn saudacao(&self) -> String {
        "Olá, meu nome é " + self.nome
    }
    
    // Método com modificador
    pub fn fazer_aniversario(&mut self) -> void
        requires self.idade < 149
        ensures self.idade == old(self.idade) + 1
    {
        self.idade += 1;
    }
    
    // Getter
    pub fn get_nome(&self) -> String {
        self.nome.clone()
    }
    
    // Setter
    pub fn set_email(&mut self, novo_email: String) -> void
        requires novo_email.contains("@")
        ensures self.email == novo_email
    {
        self.email = novo_email;
    }
    
    // Método estático
    pub static fn criar_invalida() -> ?Pessoa {
        None
    }
}
```

### 5.2 Criando Instâncias

```axiom
// Criando objeto
let pessoa = Pessoa::new(
    "João Silva".to_string(),
    30,
    "joao@email.com".to_string()
);

// Chamando métodos
let saudacao = pessoa.saudacao();
Console.println(saudacao);

// Modificando estado
pessoa.fazer_aniversario();
pessoa.set_email("joao.novo@email.com".to_string());
```

### 5.3 Encapsulamento

Axiom++ oferece três níveis de visibilidade:

```axiom
class ContaBancaria {
    // Público — acessível de qualquer lugar
    pub created_at: DateTime;
    
    // Privado — acessível apenas na classe
    saldo: f64;
    numero_conta: String;
    
    // Protegido — acessível na classe e subclasses
    id: u64;
    
    pub fn new(saldo_inicial: f64) -> Self {
        Self {
            saldo: saldo_inicial,
            numero_conta: Self::gerar_numero(),
            id: Self::gerar_id(),
            created_at: DateTime::now()
        }
    }
    
    // Acesso controlado ao saldo
    pub fn get_saldo(&self) -> f64 {
        self.saldo
    }
    
    pub fn depositar(&mut self, valor: f64) -> Result<void, String>
        requires valor > 0.0
    {
        if valor <= 0.0 {
            return Err("Valor deve ser positivo".to_string());
        }
        self.saldo += valor;
        Ok(())
    }
    
    pub fn sacar(&mut self, valor: f64) -> Result<f64, String>
        requires valor > 0.0
    {
        if valor > self.saldo {
            return Err("Saldo insuficiente".to_string());
        }
        self.saldo -= valor;
        Ok(valor)
    }
    
    // Método privado
    fn gerar_numero() -> String {
        "ACC-" + random_id()
    }
    
    static fn gerar_id() -> u64 {
        // Implementação...
        0
    }
}
```

### 5.4 Herança

```axiom
// Classe base
class Animal {
    nome: String;
    idade: u32;
    
    pub fn new(nome: String, idade: u32) -> Self {
        Self { nome, idade }
    }
    
    pub fn som(&self) -> String {
        "..."
    }
    
    pub fn info(&self) -> String {
        self.nome + " - " + self.idade.to_string() + " anos"
    }
}

// Classe derivada
class Cao extends Animal {
    raca: String;
    
    pub fn new(nome: String, idade: u32, raca: String) -> Self {
        Self { 
            nome: nome,  // Precisa referenciar campo herdado
            idade: idade,
            raca: raca 
        }
    }
    
    // Override de método
    pub override fn som(&self) -> String {
        "Au au!"
    }
    
    pub fn buscar(&self) -> String {
        self.nome + " buscou a bola!"
    }
}

class Gato extends Animal {
    pub override fn som(&self) -> String {
        "Miau!"
    }
}
```

### 5.5 Modificadores de Classe

```axiom
// Classe final (não pode ser estendida)
final class Configuracao {
    valor: i32;
    
    pub fn new(valor: i32) -> Self {
        Self { valor }
    }
}

// Classe abstrata (não pode ser instanciada)
abstract class Forma {
    x: f64;
    y: f64;
    
    pub fn new(x: f64, y: f64) -> Self {
        Self { x, y }
    }
    
    // Método abstrato (deve ser sobrescrito)
    pub abstract fn area() -> f64;
    pub abstract fn perimetro() -> f64;
    
    // Método concreto
    pub fn mover(&mut self, dx: f64, dy: f64) -> void {
        self.x += dx;
        self.y += dy;
    }
}
```

---

## 6. Interfaces e Contratos

### 6.1 Interfaces

Interfaces definem contratos que classes podem implementar:

```axiom
interface Printable {
    fn to_string() -> String;
    
    // Método default (opcional)
    default fn print(&self) -> void {
        Console.println(self.to_string());
    }
}

interface Comparable<T> {
    fn compare_to(other: &T) -> i32
        requires self.is_valid()
        ensures result >= -1 && result <= 1;
    
    fn is_valid() -> bool;
}

interface Cloneable {
    fn clone(&self) -> Self;
}
```

### 6.2 Implementação de Interfaces

```axiom
class Pessoa implements Printable, Comparable<Pessoa> {
    nome: String;
    idade: u32;
    
    pub fn new(nome: String, idade: u32) -> Self {
        Self { nome, idade }
    }
    
    // Implementando Printable
    pub override fn to_string() -> String {
        "Pessoa(nome: " + self.nome + ", idade: " + self.idade.to_string() + ")"
    }
    
    // Implementando Comparable
    pub override fn compare_to(other: &Pessoa) -> i32 {
        self.idade.cmp(&other.idade) as i32
    }
    
    pub override fn is_valid() -> bool {
        self.idade < 150 && self.nome.len() > 0
    }
}
```

### 6.3 Genéricos em Interfaces

```axiom
interface Container<T> {
    fn add(&mut self, item: T) -> void;
    fn get(&self, index: usize) -> ?T;
    fn len(&self) -> usize;
    fn is_empty(&self) -> bool;
}

class Lista<T> implements Container<T> {
    items: Vec<T>;
    
    pub fn new() -> Self {
        Self { items: Vec::new() }
    }
    
    pub override fn add(&mut self, item: T) -> void {
        self.items.push(item);
    }
    
    pub override fn get(&self, index: usize) -> ?T {
        self.items.get(index)
    }
    
    pub override fn len(&self) -> usize {
        self.items.len()
    }
    
    pub override fn is_empty(&self) -> bool {
        self.items.is_empty()
    }
}
```

---

## 7. Genéricos

### 7.1 Classes Genéricas

```axiom
class Caixa<T> {
    conteudo: ?T;
    
    pub fn new() -> Self {
        Self { conteudo: None }
    }
    
    pub fn put(&mut self, valor: T) -> void {
        self.conteudo = Some(valor);
    }
    
    pub fn get(&self) -> ?T {
        self.conteudo.clone()
    }
    
    pub fn map<U>(&self, f: Fn(T) -> U) -> ?U {
        match self.conteudo {
            Some(v) => Some(f(v)),
            None => None
        }
    }
}

// Uso
let caixa_int = Caixa::<i32>::new();
caixa_int.put(42);
let valor = caixa_int.get();

let caixa_str = Caixa::new();
caixa_str.put("hello".to_string());
```

### 7.2 Constraints (Where)

```axiom
class Par<T, U> {
    primeiro: T;
    segundo: U;
    
    pub fn new(primeiro: T, segundo: U) -> Self {
        Self { primeiro, segundo }
    }
}

// Com constraints
interface Printable {
    fn to_string() -> String;
}

class Colecao<T> where T: Printable {
    items: Vec<T>;
    
    pub fn new() -> Self {
        Self { items: Vec::new() }
    }
    
    pub fn add(&mut self, item: T) -> void {
        self.items.push(item);
    }
    
    pub fn print_all(&self) -> void {
        for item in &self.items {
            Console.println(item.to_string());
        }
    }
}

// Múltiplos constraints
fn processar<T>(item: T) -> String 
    where T: Clone + Printable + Comparable<T> 
{
    item.to_string()
}
```

---

## 8. Gestão de Memória

### 8.1 Modelo de Ownership

Axiom++ implementa ownership com regras claras:

```
┌─────────────────────────────────────────────────────────────┐
│              REGRAS DE OWNERSHIP EM AXIOM++                │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  1. CADA VALOR TEM UM ÚNICO DONO (owner)                  │
│                                                             │
│  2. PODE HAVER:                                            │
│     - Múltiplas referências imutáveis (&T)                 │
│     - OU uma única referência mutável (&mut T)             │
│                                                             │
│  3. REFERÊNCIAS NÃO PODEM OUTLIVES do valor original      │
│                                                             │
│  4. VALORES PODEM SER MOVIDOS (move semantics)             │
│                                                             │
│  5. TIPOS PODEM IMPLEMENTAR Copy (cópia trivial)           │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

```axiom
fn ownership_demo() -> void {
    // Ownership
    let s1 = String::new("hello");  // s1 é owner
    let s2 = s1;                      // s1 movido para s2
    
    // s1 não pode mais ser usado!
    
    // Clone (cópia profunda)
    let s3 = s2.clone();  // Ambos podem ser usados
    
    // Referência imutável
    let ref_s = &s3;
    let len = ref_s.len();  // OK
    // ref_s.push_str(" mundo");  // ERRO!
    
    // Referência mutável
    let ref mut s4 = &mut s3;
    s4.push_str(" mundo");  // OK
}
```

### 8.2 Modo Safe vs Unsafe

```axiom
// Modo Safe - verificações automáticas
safe fn processar_dados(data: &[i32]) -> i32 {
    let primeiro = data.get(0).unwrap_or(0);  // Bounds checking
}

// Modo Unsafe - controle manual
unsafe fn operacoes_raw() -> void {
    let mut valor = 42;
    let ptr = &mut valor as *mut i32;
    *ptr = 100;
}
```

---

## 9. Concorrência

### 9.1 Threads

```axiom
fn threads_exemplo() -> void {
    let handle = thread::spawn(|| {
        for i in 0..10 {
            Console.println("Thread: " + i.to_string());
        }
    });
    
    handle.join();
    
    // Threads com dados compartilhados
    let contador = Arc::new(Mutex::new(0i32));
    let mut handles = Vec::new();
    
    for _ in 0..10 {
        let cnt = Arc::clone(&contador);
        let handle = thread::spawn(move || {
            let mut guard = cnt.lock();
            *guard += 1;
        });
        handles.push(handle);
    }
    
    for handle in handles {
        handle.join();
    }
}
```

### 9.2 Actor Model

```axiom
actor ContaBancaria {
    saldo: f64;
    
    pub fn new(saldo_inicial: f64) -> Self {
        Self { saldo: saldo_inicial }
    }
    
    pub fn depositar(&mut self, valor: f64) -> f64 {
        self.saldo += valor;
        self.saldo
    }
    
    pub fn sacar(&mut self, valor: f64) -> Result<f64, String> {
        if valor > self.saldo {
            Err("Saldo insuficiente".to_string())
        } else {
            self.saldo -= valor;
            Ok(valor)
        }
    }
}
```

### 9.3 Async/Await

```axiom
async fn buscar_usuario(id: u64) -> Result<Usuario, Erro> {
    let resposta = await http_get("/usuarios/" + id.to_string())?;
    let usuario = parse_json::<Usuario>(resposta)?;
    Ok(usuario)
}
```

---

## 10. Programação Funcional

### 10.1 map, filter, reduce

```axiom
fn functional_demo() -> void {
    let numeros = Vec::from([1, 2, 3, 4, 5, 6, 7, 8, 9, 10]);
    
    // Map — transformação
    let dobrados = numeros
        .iter()
        .map(|&x| x * 2)
        .collect::<Vec<i32>>();
    
    // Filter — seleção
    let pares = numeros
        .iter()
        .filter(|&x| x % 2 == 0)
        .collect::<Vec<i32>>();
    
    // Reduce — agregação
    let soma = numeros
        .iter()
        .reduce(|a, b| a + b)
        .unwrap_or(0);
}
```

### 10.2 Closures

```axiom
fn closures_demo() -> void {
    let dobrar = |x: i32| x * 2;
    Console.println(dobrar(5).to_string());  // 10
    
    // Captura de variáveis
    let fator = 10;
    let multiplicar = |x| x * fator;
    Console.println(multiplicar(5).to_string());  // 50
}
```

---

## 11. Módulos e Imports

### 11.1 Módulos

```axiom
// math.axpp
module math;

pub class Vetor2D {
    x: f64;
    y: f64;
    
    pub fn new(x: f64, y: f64) -> Self {
        Self { x, y }
    }
    
    pub fn magnitude(&self) -> f64 {
        (self.x * self.x + self.y * self.y).sqrt()
    }
}

pub fn fibonacci(n: u64) -> u64 {
    if n <= 1 { return n; }
    fibonacci(n - 1) + fibonacci(n - 2)
}
```

### 11.2 Imports

```axiom
// Import específico
import math.Vetor2D;
import math.fibonacci;

// Import com alias
import math.Vetor2D as Vec2;

// Import tudo
import std.*;
```

---

## 12. Tratamento de Erros

### 12.1 Option e Result

```axiom
fn dividir(a: f64, b: f64) -> ?f64 {
    if b == 0.0 {
        None
    } else {
        Some(a / b)
    }
}

fn ler_arquivo(caminho: &str) -> Result<String, Erro> {
    if !existe(caminho) {
        return Err(Erro::ArquivoNaoEncontrado);
    }
    Ok(conteudo(caminho))
}
```

---

## 13. Anotações e Contratos Formais

### 13.1 Anotações de Complexidade

```axiom
class Algoritmos {
    @complexity(O(1))
    pub fn primeiro(lista: &[i32]) -> ?i32 {
        lista.get(0).cloned()
    }
    
    @complexity(O(n))
    pub fn buscar(lista: &[i32], alvo: i32) -> ?usize {
        for i in 0..lista.len() {
            if lista[i] == alvo {
                return Some(i);
            }
        }
        None
    }
    
    @complexity(O(n^2))
    pub fn bubble_sort(arr: &mut [i32]) -> void {
        // ...
    }
}
```

### 13.2 Contratos (Requires/Ensures)

```axiom
class Calculadora {
    pub fn dividir(a: f64, b: f64) -> f64
        requires b != 0.0, "Divisor não pode ser zero"
        ensures result.is_finite()
    {
        if b == 0.0 {
            panic("Divisão por zero!");
        }
        a / b
    }
}
```

---

## 14. Injeção de Dependência

```axiom
interface Logger {
    fn log(mensagem: String) -> void;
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

## 15. Biblioteca Padrão

### 15.1 std.core

```axiom
// String
let s = "hello".to_string();
let len = s.len();

// Option
let opt: ?i32 = Some(42);
let valor = opt.unwrap_or(0);

// Result
let res: Result<i32, String> = Ok(42);

// Vec
let mut vec = Vec::new();
vec.push(1);
```

---

## 16. Boas Práticas

### 16.1 Nomenclatura

```axiom
// Classes: PascalCase
class UserService { }
class PaymentProcessor { }

// Funções: camelCase
fn calculateTotal() -> void { }

// Variáveis: snake_case
let user_name = "John";

// Constantes: SCREAMING_SNAKE_CASE
const MAX_RETRY_COUNT = 3;
```

---

## 17. Exemplos Avançados

### 17.1 Sistema de Gestão de Estoque

```axiom
module inventory;

interface IProduct {
    fn get_id() -> u64;
    fn get_name() -> String;
    fn get_price() -> f64;
    fn get_quantity() -> u32;
}

class Product implements IProduct {
    id: u64;
    name: String;
    price: f64;
    quantity: u32;
    
    pub fn new(id: u64, name: String, price: f64, quantity: u32) -> Self
        requires price >= 0.0
        ensures self.id == id
    {
        Self { id, name, price, quantity }
    }
    
    pub override fn get_id() -> u64 { self.id }
    pub override fn get_name() -> String { self.name.clone() }
    pub override fn get_price() -> f64 { self.price }
    pub override fn get_quantity() -> u32 { self.quantity }
}

class Inventory {
    products: Map<u64, Product>;
    
    pub fn new() -> Self {
        Self { products: Map::new() }
    }
    
    pub fn add_product(&mut self, product: Product) -> void {
        self.products.set(product.get_id(), product);
    }
    
    @complexity(O(n))
    pub fn total_value(&self) -> f64 {
        self.products.values()
            .map(|p| p.get_price() * (p.get_quantity() as f64))
            .fold(0.0, |a, b| a + b)
    }
}

class Main {
    pub fn main() -> void {
        let mut inventory = Inventory::new();
        
        inventory.add_product(Product::new(1, "Laptop".to_string(), 2999.99, 10));
        inventory.add_product(Product::new(2, "Mouse".to_string(), 99.90, 50));
        
        Console.println("Valor total: R$ " + inventory.total_value().to_string());
    }
}
```

---

## 18. Referência Rápida

### 18.1 Palavras Reservadas por Categoria

| Categoria | Palavras |
|-----------|----------|
| **Controle** | `if`, `else`, `when`, `match`, `for`, `while`, `do`, `switch`, `case`, `break`, `continue`, `return`, `yield` |
| **OOP** | `class`, `interface`, `impl`, `extends`, `implements`, `public`, `private`, `protected`, `final`, `override`, `virtual`, `abstract`, `static`, `this`, `super`, `new`, `self` |
| **Módulos** | `module`, `export`, `import`, `as`, `from`, `pub` |
| **Tipos** | `type`, `enum`, `struct`, `trait`, `where`, `null`, `nil`, `void`, `never`, `any` |
| **Memória** | `safe`, `unsafe`, `mut`, `ref`, `move`, `copy`, `clone`, `drop` |
| **Concorrência** | `task`, `actor`, `spawn`, `await`, `async`, `mutex`, `channel` |
| **Contratos** | `requires`, `ensures`, `invariant` |
| **Anotações** | `@complexity`, `@inline`, `@noinline`, `@pure` |

### 18.2 Tipos Primitivos

| Tipo | Descrição |
|------|-----------|
| `i8`, `i16`, `i32`, `i64`, `i128`, `isize` | Inteiros com sinal |
| `u8`, `u16`, `u32`, `u64`, `u128`, `usize` | Inteiros sem sinal |
| `f32`, `f64` | Ponto flutuante |
| `bool` | Booleano |
| `char` | Caractere UTF-8 |
| `string` | String imutável |
| `String` | String mutável |

### 18.3 Operadores

| Operador | Descrição |
|----------|-----------|
| `+`, `-`, `*`, `/`, `%` | Aritméticos |
| `^` | Potência |
| `==`, `!=`, `<`, `>`, `<=`, `>=` | Relacionais |
| `and`, `or`, `not` | Lógicos |
| `&`, `|`, `^`, `~`, `<<`, `>>` | Bitwise |
| `=`, `+=`, `-=`, `*=` | Atribuição |
| `?` | Option type |
| `->` | Tipo de retorno |
| `&`, `&mut` | Referência |

### 18.4 Comandos CLI

| Comando | Descrição |
|---------|-----------|
| `axiom new <nome>` | Criar projeto |
| `axiom build` | Compilar |
| `axiom build --release` | Build otimizado |
| `axiom run` | Executar |
| `axiom test` | Testar |
| `axiom fmt` | Formatar |
| `axiom analyze` | Analisar código |
| `axiom package` | Gerenciar pacotes |

---

## Agradecimentos

Axiom++ é inspirada nas contribuições de:

- C++ (Bjarne Stroustrup)
- Rust (Graydon Hoare)
- Go (Robert Griesemer, Rob Pike, Ken Thompson)
- Swift (Apple)
- TypeScript (Microsoft)

---

*Documento gerado em Fevereiro 2026*
*© 2026 Axiom++ Language Team*
*Licença: MIT*
