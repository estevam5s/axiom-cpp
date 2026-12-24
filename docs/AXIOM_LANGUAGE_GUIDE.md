# Axiom++ - Guia Completo da Linguagem

**Versão:** 1.1.0  
**Última Atualização:** Fevereiro 2026

---

## Sumário

1. [Introdução](#1-introdução)
2. [Variáveis e Tipos](#2-variáveis-e-tipos)
3. [Operadores](#3-operadores)
4. [Controle de Fluxo](#4-controle-de-fluxo)
5. [Funções](#5-funções)
6. [Programação Orientada a Objetos](#6-programação-orientada-a-objetos)
7. [Interfaces](#7-interfaces)
8. [Genéricos](#8-genéricos)
9. [Tratamento de Erros](#9-tratamento-de-erros)
10. [Concorrência (Actor Model)](#10-concorrência-actor-model)
11. [Programação Funcional](#11-programação-funcional)
12. [Contratos e Anotações](#12-contratos-e-anotações)
13. [Módulos e Imports](#13-módulos-e-imports)
14. [Coleções](#14-coleções)
15. [Biblioteca Padrão](#15-biblioteca-padrão)

---

## 1. Introdução

Axiom++ é uma linguagem de programação de propósito geral que combina performance de C++ com segurança moderna.

### Hello World

```axiom
module hello;

import std.console.Console;

class Main {
    pub fn main() -> void {
        Console.println("Hello, Axiom++ World!");
    }
}
```

---

## 2. Variáveis e Tipos

### 2.1 Declaração de Variáveis

```axiom
module variables;

import std.console.Console;

class VariablesDemo {
    pub fn main() -> void {
        // Imutável por padrão
        let x = 42;
        let name = "Axiom";
        
        // Mutável
        let mut age = 25;
        age = 26;
        
        // Com tipo explícito
        let count: i32 = 100;
        let price: f64 = 19.99;
        let is_valid: bool = true;
        
        // Constante (compile-time)
        const MAX_SIZE = 1000;
        const PI = 3.14159;
        
        Console.println("x = " + x.to_string());
        Console.println("name = " + name);
        Console.println("age = " + age.to_string());
    }
}
```

### 2.2 Tipos Primitivos

| Tipo | Descrição | Exemplo |
|------|-----------|---------|
| `i8`, `i16`, `i32`, `i64` | Inteiros com sinal | `-42`, `100` |
| `u8`, `u16`, `u32`, `u64` | Inteiros sem sinal | `0`, `255` |
| `f32`, `f64` | Ponto flutuante | `3.14`, `2.718` |
| `bool` | Booleano | `true`, `false` |
| `char` | Caractere | `'A'`, `'😀'` |
| `String` | String mutável | `"hello"` |

### 2.3 Arrays

```axiom
module arrays;

import std.console.Console;

class ArrayDemo {
    pub fn main() -> void {
        // Array de tamanho fixo
        let numbers: [i32; 5] = [1, 2, 3, 4, 5];
        
        // Acessar elemento
        let first = numbers[0];
        
        // Modificar elemento
        let mut arr = numbers;
        arr[0] = 10;
        
        Console.println("First: " + first.to_string());
        Console.println("Modified: " + arr[0].to_string());
    }
}
```

### 2.4 Tuplas

```axiom
module tuples;

import std.console.Console;

class TupleDemo {
    pub fn main() -> void {
        let point = (10.5, 20.5);
        let (x, y) = point;
        
        let person = ("Alice", 30, true);
        let (name, age, active) = person;
        
        Console.println("Point: (" + x.to_string() + ", " + y.to_string() + ")");
    }
}
```

---

## 3. Operadores

### 3.1 Aritméticos

```axiom
module arithmetic;

import std.console.Console;

class ArithmeticDemo {
    pub fn main() -> void {
        let a = 10;
        let b = 3;
        
        let sum = a + b;       // 13
        let diff = a - b;      // 7
        let prod = a * b;      // 30
        let quot = a / b;      // 3
        let rem = a % b;       // 1
        let pow = a ^ b;       // 1000
        
        Console.println("Sum: " + sum.to_string());
    }
}
```

### 3.2 Relacionais

```axiom
module relational;

import std.console.Console;

class RelationalDemo {
    pub fn main() -> void {
        let a = 5;
        let b = 10;
        
        let eq = a == b;       // false
        let ne = a != b;       // true
        let lt = a < b;        // true
        let gt = a > b;        // false
        let le = a <= b;       // true
        let ge = a >= b;       // false
    }
}
```

### 3.3 Lógicos

```axiom
module logical;

import std.console.Console;

class LogicalDemo {
    pub fn main() -> void {
        let a = true;
        let b = false;
        
        let and_result = a and b;   // false
        let or_result = a or b;    // true
        let not_result = not a;     // false
    }
}
```

---

## 4. Controle de Fluxo

### 4.1 If-Else

```axiom
module ifelse;

import std.console.Console;

class IfElseDemo {
    pub fn main() -> void {
        let score = 85;
        
        if score >= 90 {
            Console.println("A");
        } else if score >= 80 {
            Console.println("B");
        } else if score >= 70 {
            Console.println("C");
        } else {
            Console.println("F");
        }
    }
}
```

### 4.2 Match (Pattern Matching)

```axiom
module matchdemo;

import std.console.Console;

enum Status {
    Pending,
    Running,
    Completed,
    Failed
}

class MatchDemo {
    pub fn main() -> void {
        let status = Status::Running;
        
        match status {
            Status::Pending => Console.println("Pending..."),
            Status::Running => Console.println("Running!"),
            Status::Completed => Console.println("Done!"),
            Status::Failed => Console.println("Failed!")
        }
        
        // With value
        let value = match status {
            Status::Completed => 100,
            Status::Running => 50,
            _ => 0
        };
    }
}
```

### 4.3 Loops

```axiom
module loops;

import std.console.Console;

class LoopsDemo {
    pub fn main() -> void {
        // For loop com range
        for i in 0..5 {
            Console.println(i.to_string());
        }
        
        // While
        let mut count = 0;
        while count < 3 {
            count += 1;
        }
        
        // Do-while
        let mut input = 0;
        do {
            input += 1;
        } while input < 2;
    }
}
```

---

## 5. Funções

### 5.1 Funções Básicas

```axiom
module functions;

import std.console.Console;

class FunctionDemo {
    // Função sem retorno
    pub fn greet(name: String) -> void {
        Console.println("Hello, " + name + "!");
    }
    
    // Função com retorno
    pub fn add(a: i32, b: i32) -> i32 {
        a + b
    }
    
    // Função com tipo de retorno explícito
    pub fn multiply(a: i32, b: i32) -> i32 {
        return a * b;
    }
    
    pub fn main() -> void {
        greet("Axiom".to_string());
        let result = add(5, 3);
        Console.println("5 + 3 = " + result.to_string());
    }
}
```

### 5.2 Funções com Parâmetros Opcionais

```axiom
module optparams;

import std.console.Console;

class OptionalParamsDemo {
    pub fn create_user(name: String, age: i32, active: bool = true) -> void {
        Console.println("User: " + name + ", Age: " + age.to_string());
    }
    
    pub fn main() -> void {
        create_user("Alice".to_string(), 30);
        create_user("Bob".to_string(), 25, false);
    }
}
```

### 5.3 Closures

```axiom
module closures;

import std.console.Console;

class ClosureDemo {
    pub fn main() -> void {
        let dobro = |x: i32| x * 2;
        Console.println("Dobro de 5: " + dobro(5).to_string());
        
        let fator = 10;
        let multiplicar = |x| x * fator;
        Console.println("5 * 10: " + multiplicar(5).to_string());
    }
}
```

---

## 6. Programação Orientada a Objetos

### 6.1 Classes

```axiom
module classes;

import std.console.Console;

class Person {
    name: String;
    age: i32;
    
    pub fn new(name: String, age: i32) -> Self {
        Self { name, age }
    }
    
    pub fn greet(&self) -> String {
        "Hello, I'm " + self.name
    }
    
    pub fn set_age(&mut self, new_age: i32) -> void {
        self.age = new_age;
    }
}

class ClassDemo {
    pub fn main() -> void {
        let person = Person::new("Alice".to_string(), 30);
        Console.println(person.greet());
        
        person.set_age(31);
    }
}
```

### 6.2 Herança

```axiom
module inheritance;

import std.console.Console;

class Animal {
    name: String;
    
    pub fn new(name: String) -> Self {
        Self { name }
    }
    
    pub fn speak(&self) -> String {
        "..."
    }
}

class Dog extends Animal {
    breed: String;
    
    pub fn new(name: String, breed: String) -> Self {
        Self { name: name, breed: breed }
    }
    
    pub override fn speak(&self) -> String {
        self.name + " says: Woof!"
    }
}

class InheritanceDemo {
    pub fn main() -> void {
        let dog = Dog::new("Rex".to_string(), "Labrador".to_string());
        Console.println(dog.speak());
    }
}
```

### 6.3 Encapsulamento

```axiom
module encapsulation;

import std.console.Console;

class BankAccount {
    // Público
    pub account_number: String;
    
    // Privado
    balance: f64;
    
    pub fn new(account_number: String, initial_balance: f64) -> Self {
        Self { account_number, balance: initial_balance }
    }
    
    pub fn deposit(&mut self, amount: f64) -> void {
        if amount > 0.0 {
            self.balance += amount;
        }
    }
    
    pub fn withdraw(&mut self, amount: f64) -> bool {
        if amount > 0.0 && amount <= self.balance {
            self.balance -= amount;
            return true;
        }
        false
    }
    
    pub fn get_balance(&self) -> f64 {
        self.balance
    }
}

class EncapsulationDemo {
    pub fn main() -> void {
        let mut account = BankAccount::new("12345".to_string(), 1000.0);
        account.deposit(500.0);
        
        Console.println("Balance: $" + account.get_balance().to_string());
    }
}
```

---

## 7. Interfaces

### 7.1 Definição de Interface

```axiom
module interfaces;

import std.console.Console;

interface Printable {
    fn to_string() -> String;
    
    default fn print(&self) -> void {
        Console.println(self.to_string());
    }
}

interface Comparable<T> {
    fn compare_to(&self, other: &T) -> i32;
}

class Person implements Printable, Comparable<Person> {
    name: String;
    age: i32;
    
    pub fn new(name: String, age: i32) -> Self {
        Self { name, age }
    }
    
    pub override fn to_string() -> String {
        self.name + " (" + self.age.to_string() + ")"
    }
    
    pub override fn compare_to(&self, other: &Person) -> i32 {
        self.age.cmp(&other.age) as i32
    }
}

class InterfaceDemo {
    pub fn main() -> void {
        let p1 = Person::new("Alice".to_string(), 30);
        let p2 = Person::new("Bob".to_string(), 25);
        
        p1.print();
        
        let cmp = p1.compare_to(&p2);
        Console.println("Comparison: " + cmp.to_string());
    }
}
```

---

## 8. Genéricos

### 8.1 Classes Genéricas

```axiom
module generics;

import std.console.Console;

class Box<T> {
    value: ?T;
    
    pub fn new() -> Self {
        Self { value: None }
    }
    
    pub fn put(&mut self, val: T) -> void {
        self.value = Some(val);
    }
    
    pub fn get(&self) -> ?T {
        self.value
    }
}

class GenericDemo {
    pub fn main() -> void {
        let mut int_box = Box::<i32>::new();
        int_box.put(42);
        
        let mut str_box = Box::<String>::new();
        str_box.put("Hello".to_string());
        
        Console.println("Int: " + int_box.get().unwrap_or(0).to_string());
    }
}
```

### 8.2 Constraints

```axiom
module constraints;

import std.console.Console;

interface Describable {
    fn describe(&self) -> String;
}

class Container<T> where T: Describable {
    items: Vec<T>;
    
    pub fn new() -> Self {
        Self { items: Vec::new() }
    }
    
    pub fn add(&mut self, item: T) -> void {
        self.items.push(item);
    }
    
    pub fn describe_all(&self) -> void {
        for item in &self.items {
            Console.println(item.describe());
        }
    }
}

class ConstraintDemo {
    pub fn main() -> void {
        let mut container = Container::<String>::new();
        container.add("Item 1".to_string());
        container.add("Item 2".to_string());
        container.describe_all();
    }
}
```

---

## 9. Tratamento de Erros

### 9.1 Option

```axiom
module optiondemo;

import std.console.Console;

class OptionDemo {
    pub fn find_user(id: u64) -> ?String {
        if id == 1 {
            return Some("Alice".to_string());
        }
        None
    }
    
    pub fn main() -> void {
        let user = find_user(1);
        
        match user {
            Some(name) => Console.println("Found: " + name),
            None => Console.println("User not found")
        }
        
        // With default
        let name = user.unwrap_or("Unknown".to_string());
    }
}
```

### 9.2 Result

```axiom
module resultdemo;

import std.console.Console;

class ResultDemo {
    pub fn divide(a: f64, b: f64) -> Result<f64, String> {
        if b == 0.0 {
            return Err("Division by zero".to_string());
        }
        Ok(a / b)
    }
    
    pub fn main() -> void {
        let result = divide(10.0, 2.0);
        
        match result {
            Ok(value) => Console.println("Result: " + value.to_string()),
            Err(e) => Console.println("Error: " + e)
        }
    }
}
```

---

## 10. Concorrência (Actor Model)

### 10.1 Actors

```axiom
module actors;

import std.console.Console;

actor Counter {
    count: i32;
    
    pub fn new() -> Self {
        Self { count: 0 }
    }
    
    pub fn increment(&mut self, amount: i32) -> i32 {
        self.count += amount;
        self.count
    }
    
    pub fn get_count(&self) -> i32 {
        self.count
    }
}

class ActorDemo {
    pub fn main() -> void {
        let counter = Counter::new();
        
        // Actor messages would be handled asynchronously
        Console.println("Counter created");
    }
}
```

---

## 11. Programação Funcional

### 11.1 Map, Filter, Reduce

```axiom
module functional;

import std.console.Console;

class FunctionalDemo {
    pub fn main() -> void {
        let numbers = vec![1, 2, 3, 4, 5];
        
        // Map - transformação
        let dobrados: Vec<i32> = numbers
            .iter()
            .map(|&x| x * 2)
            .collect();
        
        // Filter - seleção
        let pares: Vec<i32> = numbers
            .iter()
            .filter(|&x| x % 2 == 0)
            .collect();
        
        // Reduce - agregação
        let soma = numbers
            .iter()
            .fold(0, |acc, &x| acc + x);
        
        Console.println("Soma: " + soma.to_string());
    }
}
```

---

## 12. Contratos e Anotações

### 12.1 Requires/Ensures

```axiom
module contracts;

import std.console.Console;

class Calculator {
    pub fn divide(a: f64, b: f64) -> f64
        requires b != 0.0, "Divisor não pode ser zero"
    {
        if b == 0.0 {
            panic("Divisão por zero!");
        }
        a / b
    }
    
    pub fn factorial(n: u64) -> u64
        requires n <= 20
    {
        if n <= 1 { return 1; }
        n * Self::factorial(n - 1)
    }
}

class ContractDemo {
    pub fn main() -> void {
        let calc = Calculator::new();
        let result = calc.divide(10.0, 2.0);
        Console.println("10 / 2 = " + result.to_string());
    }
}
```

### 12.2 Anotações de Complexidade

```axiom
module complexity;

import std.console.Console;

class Algorithms {
    @complexity(O(1))
    pub fn get_first(arr: &[i32]) -> ?i32 {
        if arr.len() > 0 {
            Some(arr[0])
        } else {
            None
        }
    }
    
    @complexity(O(n))
    pub fn find(arr: &[i32], target: i32) -> ?usize {
        for i in 0..arr.len() {
            if arr[i] == target {
                return Some(i);
            }
        }
        None
    }
    
    @complexity(O(n^2))
    pub fn bubble_sort(arr: &mut [i32]) -> void {
        // Sorting implementation
    }
}
```

---

## 13. Módulos e Imports

```axiom
module modules;

import std.console.Console;

// Uso de módulos
module math {
    pub class Vector2D {
        x: f64;
        y: f64;
        
        pub fn new(x: f64, y: f64) -> Self {
            Self { x, y }
        }
    }
}

class ModuleDemo {
    pub fn main() -> void {
        Console.println("Modules demo");
    }
}
```

---

## 14. Coleções

### 14.1 Vec

```axiom
module collections;

import std.console.Console;

class CollectionsDemo {
    pub fn main() -> void {
        // Criar Vec
        let mut vec = Vec::new();
        vec.push(1);
        vec.push(2);
        vec.push(3);
        
        // Com valores iniciais
        let vec2 = vec![1, 2, 3, 4, 5];
        
        // Acessar
        let first = vec.get(0);
        
        // Iterar
        for item in &vec {
            Console.println(item.to_string());
        }
    }
}
```

### 14.2 Map

```axiom
module mapdemo;

import std.console.Console;

class MapDemo {
    pub fn main() -> void {
        let mut map = Map::new();
        
        map.set("name".to_string(), "Alice".to_string());
        map.set("age".to_string(), "30".to_string());
        
        // Acessar
        let name = map.get("name".to_string());
        
        // Verificar
        if map.contains("age".to_string()) {
            Console.println("Age found!");
        }
    }
}
```

---

## 15. Biblioteca Padrão

### 15.1 std.console.Console

```axiom
module console_demo;

import std.console.Console;

class ConsoleDemo {
    pub fn main() -> void {
        Console.println("Hello!");
        Console.print("No newline ");
        Console.print("continues...");
        Console.println("");
        
        // Ler input
        // let input = Console.read_line();
    }
}
```

### 15.2 std.math

```axiom
module math_demo;

import std.console.Console;

class MathDemo {
    pub fn main() -> void {
        let pi = Math::PI;
        let raiz = Math::sqrt(16.0);
        let potencia = Math::pow(2.0, 3.0);
        
        Console.println("PI: " + pi.to_string());
        Console.println("sqrt(16): " + raiz.to_string());
        Console.println("2^3: " + potencia.to_string());
    }
}
```

### 15.3 std.time

```axiom
module time_demo;

import std.console.Console;

class TimeDemo {
    pub fn main() -> void {
        let now = DateTime::now();
        Console.println("Now: " + now.to_string());
        
        let duration = Duration::from_seconds(60);
        Console.println("1 minute: " + duration.to_string());
    }
}
```

---

*Documentação Axiom++ v1.1.0*
