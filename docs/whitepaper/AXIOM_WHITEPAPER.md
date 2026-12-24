# Axiom++ — Whitepaper Técnico Oficial

**Versão:** 1.0  
**Data:** Fevereiro 2026  
**Autor:** Equipe Axiom++  
**Licença:** MIT  

---

## 1. Filosofia da Linguagem

### 1.1 Propósito

Axiom++ é uma linguagem de programação de propósito geral, fortemente orientada a objetos, projetada para fornecer **performance de nível C++** com **segurança moderna** e **expressividade contemporânea**. A linguagem serve como ponte entre o controle de baixo nível e abstrações de alto nível, permitindo que desenvolvedores escrevam código correto, manutenção facilitada e execução otimizada.

A Axiom++ foi criada para resolver um problema fundamental na engenharia de software moderna: a necessidade de uma linguagem que combine o poder e controle do C++ com as garantias de segurança e produtividade de linguagens modernas como Rust, mas mantendo a curva de aprendizado acessível e a familiaridade para programadores C++.

### 1.2 Público-Alvo

A Axiom++ direciona-se a vários perfis de desenvolvedores:

- **Desenvolvedores C++** que desejam segurança de memória sem abandonar o controle de baixo nível
- **Engenheiros de sistemas** que necessitam de performance previsível e determinística
- **Arquitetos de software** que valorizam SOLID e design orientado a objetos formalizado
- **Desenvolvedores de aplicações críticas** que precisam de contratos formais e verificação de complexidade
- **Equipes enterprise** que requerem injeção de dependência nativa e modularização robusta

### 1.3 Problemas que Resolve

Axiom++ ataca diretamente deficiências existentes em linguagens contemporâneas:

1. **Memória insegura em C++**: O modo `safe` fornece garantias de memória sem overhead em runtime
2. **Curva íngreme de Rust**: Sintaxe mais acessível para desenvolvedores vindos de C++
3. **Ausência de contratos formais**: Sistema de contratos integrado nativamente
4. **Complexidade algorítmica desconhecida**: Anotações formais Big-O verificadas em compile-time
5. **Dependency Injection complexo**: Sistema nativo de DI com decorators
6. **Módulos incompletos**: Sistema de módulos moderno com versionamento semântico

### 1.4 Diferencial Competitivo

| Característica | Axiom++ | C++ | Rust | Go |
|----------------|---------|-----|------|-----|
| Sistema de contratos | Nativo | ❌ | ❌ | ❌ |
| Anotações Big-O | @complexity(O(n)) | ❌ | ❌ | ❌ |
| DI nativa | @inject | ❌ | ❌ | Parcial |
| Safe/Unsafe mode | Dual mode | ❌ | ✓ | ❌ |
| Genéricos | ✓ | ✓ | ✓ | Limitado |
| Herança múltipla | ✓ | ✓ | ❌ | ❌ |
| Actor model | Nativo | ❌ | ✓ (tokio) | ✓ |
| Compilação via LLVM | ✓ | ✓ (Clang) | ✓ | ✓ |
| Targets | Multi | Multi | Multi | Limited |

---

## 2. Manifesto Técnico

### 2.1 Princípios Fundamentais

A Axiom++ baseia-se em cinco pilares fundamentais que guiam todas as decisões de design:

**1. Performance Zero-Cost**
Abstrações não devem impor overhead. Cada feature da linguagem é projetada para ter custo zero quando não utilizada. O compilador elimina completamente código desnecessário em tempo de compilação.

**2. Segurança com Controle**
O desenvolvedor escolhe o nível de segurança. O modo `safe` garante memory safety total, enquanto `unsafe` permite controle fino quando necessário. Nenhum runtime overhead é pago por features não utilizadas.

**3. Contratos como Primeira Classe**
Especificações de software devem ser executáveis. Pré-condições, pós-condições e invariantes são parte da linguagem, verificadas em tempo de compilação ou runtime.

**4. Design Orientado a Objetos Formal**
SOLID não é apenas uma recomendação — é implementado nativamente. Interfaces, herança, encapsulamento e polimorfismo são complementados por injeção de dependência e composição explícita.

**5. Previsibilidade Algorítmica**
Complexidade computacional é uma especificação. Anotações Big-O permitem análise estática de performance, detectando regressions antes que cheguem à produção.

### 2.2 Arquitetura Orientada a Objetos como Núcleo

Axiom++ implementa um modelo de objetos completo:

- **Classes** como unidade primária de organização
- **Interfaces** como contratos abstratos (similar a protocolos Rust ou traits)
- **Herança simples** com implementação de múltiplas interfaces
- **Composição preferida** sobre herança (princípio compositional)
- **Encapsulamento granular**: `public`, `private`, `protected`
- **Métodos estáticos e de instância**
- **Propriedades com getters/setters automáticos**

### 2.3 Performance e Previsibilidade

Axiom++ garante performance previsível através de:

- **Alocação estática preferida**: Stack allocation por padrão
- **Zero-cost abstractions**: Iterators, optionals, results
- **Inlining agressivo**: O compilador inline automaticamente quando benéfico
- **Sem garbage collector**: Memory management determinístico
- **Compile-time evaluation**: Constexpr/consteval para computação em compilação
- **Cache-friendly**: Estruturas de dados otimizadas para cache

---

## 3. Sintaxe Base

### 3.1 Hello World

```axiom
// hello_world.axpp
module io;

import std.console.Console;

class HelloWorld {
    pub fn main() -> void {
        Console.println("Hello, Axiom++ World!");
    }
}
```

**Compilação e execução:**
```bash
$ axiom build hello_world.axpp -o hello
$ ./hello
Hello, Axiom++ World!
```

### 3.2 Declaração de Classe

```axiom
module ecommerce;

class Product {
    // Campos privados (encapsulamento)
    id: u64;
    name: String;
    price: f64;
    stock: u32;
    
    // Construtor primário
    pub fn new(id: u64, name: String, price: f64, stock: u32) -> Self
        requires id > 0
        requires price >= 0.0
        requires stock >= 0
        ensures self.id == id && self.name == name
    {
        Self { id, name, price, stock }
    }
    
    // Getter automático (syntactic sugar)
    pub fn get_id() -> u64 { self.id }
    pub fn get_name() -> String { self.name }
    
    // Setter com validação
    pub fn set_price(new_price: f64) -> void
        requires new_price >= 0.0
        ensures self.price == new_price
    {
        self.price = new_price;
    }
    
    // Método de instância
    pub fn is_available() -> bool {
        self.stock > 0
    }
    
    // Método estático
    pub static fn create_default() -> Self {
        Self { 
            id: 0, 
            name: "Unknown".to_string(), 
            price: 0.0, 
            stock: 0 
        }
    }
}
```

### 3.3 Herança

```axiom
module shapes;

// Classe base
class Shape {
    x: f64;
    y: f64;
    
    pub fn new(x: f64, y: f64) -> Self {
        Self { x, y }
    }
    
    // Virtual permite sobrescrita
    pub virtual fn area() -> f64 {
        0.0
    }
    
    pub virtual fn perimeter() -> f64 {
        0.0
    }
}

// Herança com extends
class Circle extends Shape {
    radius: f64;
    
    pub fn new(x: f64, y: f64, radius: f64) -> Self
        requires radius > 0.0
        ensures self.radius == radius
    {
        Self { x: x, y: y, radius: radius }
    }
    
    // Override explícito
    pub override fn area() -> f64 {
        3.14159 * self.radius * self.radius
    }
    
    pub override fn perimeter() -> f64 {
        2.0 * 3.14159 * self.radius
    }
}

class Rectangle extends Shape {
    width: f64;
    height: f64;
    
    pub fn new(x: f64, y: f64, width: f64, height: f64) -> Self
        requires width > 0.0 && height > 0.0
    {
        Self { x: x, y: y, width: width, height: height }
    }
    
    pub override fn area() -> f64 {
        self.width * self.height
    }
    
    pub override fn perimeter() -> f64 {
        2.0 * (self.width + self.height)
    }
}
```

### 3.4 Interface (Contract)

```axiom
module sorting;

interface Comparable<T> {
    // Assinatura de método
    fn compare_to(other: &T) -> i32
        requires self.is_valid()
        ensures result >= -1 && result <= 1;
    
    // Método com anotação de complexidade
    @complexity(O(1))
    fn hash() -> u64
        ensures result != 0;
    
    fn is_valid() -> bool;
}

interface Printable {
    fn to_string() -> String;
    
    fn print() -> void {
        Console.println(self.to_string());
    }
}

// Implementação de interface
class Person implements Comparable<Person>, Printable {
    name: String;
    age: u32;
    
    pub fn new(name: String, age: u32) -> Self
        requires name.len() > 0
        ensures self.name == name && self.age == age
    {
        Self { name, age }
    }
    
    pub override fn compare_to(other: &Person) -> i32 {
        self.age.cmp(&other.age) as i32
    }
    
    @complexity(O(1))
    pub override fn hash() -> u64 {
        self.name.hash() ^ (self.age as u64 * 31)
    }
    
    pub override fn is_valid() -> bool {
        self.age < 150 && self.name.len() > 0
    }
    
    pub override fn to_string() -> String {
        "Person(name: " + self.name + ", age: " + self.age.to_string() + ")"
    }
}
```

### 3.5 Implementação de Módulos

```axiom
// math.axpp - Módulo de matemática
module math;

pub class Vector2D {
    x: f64;
    y: f64;
    
    pub fn new(x: f64, y: f64) -> Self {
        Self { x, y }
    }
    
    pub fn add(&self, other: &Vector2D) -> Vector2D {
        Vector2D::new(self.x + other.x, self.y + other.y)
    }
    
    pub fn magnitude(&self) -> f64 {
        (self.x * self.x + self.y * self.y).sqrt()
    }
    
    pub fn normalize(&self) -> Vector2D
        requires self.magnitude() > 0.0
    {
        let mag = self.magnitude();
        Vector2D::new(self.x / mag, self.y / mag)
    }
}

// Implementação de trait para Vector2D
impl MathOperations for Vector2D {
    pub fn abs(&self) -> f64 {
        self.magnitude()
    }
}
```

### 3.6 Encapsulamento

```axiom
module bank;

class BankAccount {
    // Privado - acessível apenas dentro da classe
    balance: f64;
    account_number: String;
    
    // Protegido - acessível na classe e subclasses
    id: u64;
    
    // Público - acessível de qualquer lugar
    pub created_at: DateTime;
    
    pub fn new(initial_balance: f64) -> Self
        requires initial_balance >= 0.0
    {
        Self {
            balance: initial_balance,
            account_number: Self::generate_account_number(),
            id: Self::generate_id(),
            created_at: DateTime::now()
        }
    }
    
    // Acesso controlado ao saldo
    pub fn get_balance(&self) -> f64 {
        self.balance
    }
    
    pub fn deposit(&mut self, amount: f64) -> Result<void, String>
        requires amount > 0.0
    {
        if amount <= 0.0 {
            return Err("Invalid amount".to_string());
        }
        self.balance += amount;
        Ok(())
    }
    
    pub fn withdraw(&mut self, amount: f64) -> Result<f64, String>
        requires amount > 0.0
        ensures if result.is_ok() { result.unwrap() <= old(self.balance) }
    {
        if amount > self.balance {
            return Err("Insufficient funds".to_string());
        }
        self.balance -= amount;
        Ok(amount)
    }
    
    // Método privado
    fn generate_account_number() -> String {
        // Implementação...
        "ACC-000000".to_string()
    }
    
    static fn generate_id() -> u64 {
        // Implementação...
        0
    }
}
```

### 3.7 Injeção de Dependência

```axiom
module di;

interface Logger {
    fn log(level: LogLevel, message: String) -> void;
    fn debug(message: String) -> void;
    fn error(message: String) -> void;
}

interface Cache<T> {
    fn get(key: String) -> Option<T>;
    fn set(key: String, value: T) -> void;
    fn delete(key: String) -> void;
}

class ConsoleLogger implements Logger {
    pub fn log(level: LogLevel, message: String) -> void {
        Console.println("[{}] {}", level.to_string(), message);
    }
    
    pub fn debug(message: String) -> void {
        self.log(LogLevel::Debug, message);
    }
    
    pub fn error(message: String) -> void {
        self.log(LogLevel::Error, message);
    }
}

class FileCache<T> implements Cache<T> {
    path: String;
    
    pub fn new(path: String) -> Self {
        Self { path }
    }
    
    pub fn get(key: String) -> Option<T> { /* ... */ None }
    pub fn set(key: String, value: T) -> void { /* ... */ }
    pub fn delete(key: String) -> void { /* ... */ }
}

// Injeção via construtor
class UserRepository {
    @inject
    logger: &Logger;
    
    @inject
    cache: &Cache<User>;
    
    pub fn new(@inject logger: &Logger, @inject cache: &Cache<User>) -> Self {
        Self { logger, cache }
    }
    
    pub fn find_by_id(id: u64) -> Option<User> {
        self.logger.debug("Looking up user " + id.to_string());
        // ...
        None
    }
}

// Container de injeção de dependência
fn main() -> void {
    let container = DIContainer::new();
    
    // Binding de interface para implementação
    container.bind::<Logger>().to::<ConsoleLogger>();
    container.bind::<Cache<User>>().to_instance(FileCache::new("/tmp/cache"));
    
    // Resolução automática com injeção
    let user_repo = container.resolve::<UserRepository>();
    
    let user = user_repo.find_by_id(1);
}
```

### 3.8 Concorrência

```axiom
module concurrent;

// Thread básica
fn parallel_processing() -> void {
    let handle = thread::spawn(|| {
        for i in 0..1000 {
            Console.println("Worker: " + i.to_string());
        }
    });
    
    handle.join();
}

// Task assíncrona
async fn fetch_data(url: String) -> Result<String, String> {
    let response = await HttpClient::get(url);
    match response {
        Ok(resp) => Ok(resp.body()),
        Err(e) => Err(e.message())
    }
}

// Actor
actor BankAccountActor {
    balance: i64;
    
    pub fn new(initial: i64) -> Self {
        Self { balance: initial }
    }
    
    pub fn deposit(amount: i64) -> i64 {
        self.balance += amount;
        self.balance
    }
    
    pub fn withdraw(amount: i64) -> Result<i64, String> {
        if self.balance >= amount {
            self.balance -= amount;
            Ok(self.balance)
        } else {
            Err("Insufficient funds".to_string())
        }
    }
    
    pub fn get_balance() -> i64 {
        self.balance
    }
}

// Channel para comunicação entre threads
fn channel_example() -> void {
    let (tx, rx) = Channel::new<i32>();
    
    thread::spawn(|| {
        for i in 0..10 {
            tx.send(i);
        }
    });
    
    for _ in 0..10 {
        let value = rx.recv();
        Console.println("Received: " + value.to_string());
    }
}

// Mutex para estado compartilhado
fn mutex_example() -> void {
    let counter = Mutex::new(0i32);
    
    let handles = (0..10).map(|_| {
        thread::spawn(|| {
            let mut guard = counter.lock();
            *guard += 1;
        })
    });
    
    for handle in handles {
        handle.join();
    }
    
    Console.println("Counter: " + counter.get().to_string());
}
```

### 3.9 Programação Funcional (map/filter/reduce)

```axiom
module functional;

class FunctionalExamples {
    @complexity(O(n))
    pub fn map_example() -> void {
        let numbers = List::from([1, 2, 3, 4, 5]);
        
        // map - transformação
        let doubled = numbers.map(|x| x * 2);
        // Resultado: [2, 4, 6, 8, 10]
        
        // filter - seleção
        let evens = numbers.filter(|x| x % 2 == 0);
        // Resultado: [2, 4]
        
        // reduce - agregação
        let sum = numbers.reduce(0, |acc, x| acc + x);
        // Resultado: 15
        
        // flatmap - map + flatten
        let nested = List::from([[1, 2], [3, 4], [5]]);
        let flat = nested.flatmap(|x| x);
        // Resultado: [1, 2, 3, 4, 5]
        
        // Method chaining
        let result = numbers
            .iter()
            .filter(|&x| x > 0)
            .map(|&x| x * x)
            .fold(0, |a, b| a + b);
        // Resultado: 55
    }
    
    @complexity(O(n log n))
    pub fn sort_and_process() -> void {
        let data = List::from([5, 2, 8, 1, 9, 3, 7, 4, 6]);
        
        let sorted = data
            .sorted()                    // O(n log n)
            .distinct()                  // O(n)
            .skip(2)                      // O(1)
            .take(5);                     // O(1)
    }
    
    // Composição de funções
    pub fn function_composition() -> void {
        // Composição: f(g(x))
        let add_one = |x: i32| x + 1;
        let double = |x: i32| x * 2;
        let square = |x: i32| x * x;
        
        // compose: compose(f, g)(x) = f(g(x))
        let add_one_then_double = compose(add_one, double);
        let result = add_one_then_double(5);  // (5 + 1) * 2 = 12
        
        // pipe: pipe(x, f, g) = g(f(x))
        let piped = pipe(5, add_one, double, square);
        // ((5 + 1) * 2)^2 = 144
    }
    
    // Currying
    pub fn currying_example() -> void {
        let add = |a: i32| -> Fn(i32) -> i32 {
            |b: i32| a + b
        };
        
        let add_five = add(5);
        let ten = add_five(5);  // 10
    }
    
    // Partial application
    pub fn partial_application() -> void {
        fn multiply(a: i32, b: i32) -> i32 { a * b }
        
        let double = partial(multiply, 2);
        let result = double(5);  // 10
    }
}
```

### 3.10 Anotação Formal de Complexidade Big-O

```axiom
module algorithms;

// Anotação de complexidade em métodos
class SortingAlgorithms {
    @complexity(O(n^2))
    pub fn bubble_sort(arr: &mut List<i32>) -> void {
        let n = arr.len();
        for i in 0..n {
            for j in 0..(n - i - 1) {
                if arr.get(j) > arr.get(j + 1) {
                    arr.swap(j, j + 1);
                }
            }
        }
    }
    
    @complexity(O(n log n))
    pub fn merge_sort(arr: &List<i32>) -> List<i32> {
        if arr.len() <= 1 {
            return arr.clone();
        }
        
        let mid = arr.len() / 2;
        let left = self.merge_sort(&arr[0..mid]);
        let right = self.merge_sort(&arr[mid..]);
        
        self.merge(&left, &right)
    }
    
    @complexity(O(n))
    pub fn linear_search(arr: &List<i32>, target: i32) -> Option<usize> {
        for i in 0..arr.len() {
            if arr.get(i) == target {
                return Some(i);
            }
        }
        None
    }
    
    @complexity(O(log n))
    pub fn binary_search(arr: &List<i32>, target: i32) -> Option<usize> {
        let mut left = 0usize;
        let mut right = arr.len();
        
        while left < right {
            let mid = left + (right - left) / 2;
            match arr.get(mid).cmp(&target) {
                Ordering::Equal => return Some(mid),
                Ordering::Less => left = mid + 1,
                Ordering::Greater => right = mid,
            }
        }
        None
    }
    
    @complexity(O(1))
    pub fn get_first(arr: &List<i32>) -> Option<i32> {
        arr.get(0)
    }
    
    @complexity(O(n))
    @space(O(n))
    pub fn fibonacci(n: u64) -> u64 {
        if n <= 1 {
            return n;
        }
        self.fibonacci(n - 1) + self.fibonacci(n - 2)
    }
    
    @complexity(O(n))
    @space(O(1))
    pub fn fibonacci_iterative(n: u64) -> u64 {
        if n <= 1 {
            return n;
        }
        
        let mut a = 0u64;
        let mut b = 1u64;
        
        for _ in 2..=n {
            let temp = a + b;
            a = b;
            b = temp;
        }
        
        b
    }
}

// Análise automática de complexidade
fn analyze_complexity() -> void {
    let analyzer = ComplexityAnalyzer::new();
    let result = analyzer.analyze_file("algorithms.axpp");
    
    Console.println("Complexities found:");
    for finding in result.findings {
        Console.println("  {}:{} - {} - {}", 
            finding.file, 
            finding.line, 
            finding.annotation, 
            finding.verified);
    }
}
```

### 3.11 Geração de Executável

```bash
# Criar novo projeto
$ axiom new my_app
Created project 'my_app' with structure:
  my_app/
  ├── src/
  │   └── main.axpp
  ├── axiom.json
  └── README.md

# Build debug
$ axiom build
Compiling...
  ✓ Lexer
  ✓ Parser
  ✓ Semantic Analysis
  ✓ LLVM Codegen
  ✓ Linking
Build complete: my_app

# Build release otimizado
$ axiom build --release
Compiling with optimizations...
  ✓ Optimizations applied (O3)
Build complete: my_app (optimized)

# Build com输出 de C++
$ axiom build --emit-cpp
Compiling...
  Output: build/src/main.cpp

# Executar
$ axiom run
Hello, Axiom++ World!

# Cross-compilation
$ axiom build --target x86_64-pc-linux-gnu
Cross-compiling for linux...
$ axiom build --target aarch64-apple-darwin
Cross-compiling for apple silicon...

# Análise de complexidade
$ axiom analyze --complexity
Analyzing complexity annotations...
  algorithms.axpp:15 - bubble_sort - O(n^2) ✓ VERIFIED
  algorithms.axpp:23 - merge_sort - O(n log n) ✓ VERIFIED
  algorithms.axpp:35 - linear_search - O(n) ✓ VERIFIED
  algorithms.axpp:45 - binary_search - O(log n) ✓ VERIFIED
```

---

## 4. Lista Oficial de Palavras Reservadas

### 4.1 Palavras Reservadas Exclusivas Axiom++

A Axiom++ utiliza palavras reservadas que não conflitam com C++ padrão, garantindo lexing e parsing sem ambiguidades.

#### Controle de Fluxo
```
if          else        when        match
for         while       do          switch
case        break       continue    return
yield       goto
```

#### Orientação a Objetos
```
class       interface   impl        extends
implements  public      private     protected
final       override    virtual     abstract
static      this        super       new
delete      self
```

#### Módulos e Imports
```
module      export      import      as
from        pub         use
```

#### Sistema de Tipos
```
type        enum        struct      trait
where       is          as          cast
typeof      sizeof      instanceof  null
nil         void        never       any
```

#### Memória e Segurança
```
safe        unsafe      mut         ref
move        copy        borrow      own
raw         pin         alloc       dealloc
drop        clone       default
```

#### Concorrência
```
task        actor       spawn       await
async       sync        mutex       channel
send        receive     select      lock
unlock      thread
```

#### Contratos e Anotações
```
requires    ensures     invariant   pre
post        contract    assert      assume
proof       @complexity @time       @space
@inline     @noinline   @export     @deprecated
@unsafe     @pure       @virtual    @override
```

#### Programação Funcional
```
map         filter      reduce      fold
flatmap     compose     pipe        curry
partial
```

#### Tratamento de Erros
```
try         catch       finally     throw
throws      rethrow     Result      Option
Ok          Err         Some        None
```

#### Literais e Operadores
```
true        false
and         or          not         xor
in          notin       is          isnot
```

#### Outros
```
const       constexpr   consteval   inline
noexcept    operator    friend      using
alias       namespace   template
```

### 4.2 Palavras Reservadas do Sistema

```
_           // Wildcard
_1          // Identador automático
__LINE__    // Macro de linha
__FILE__    // Macro de arquivo
__COLUMN__  // Macro de coluna
```

---

## 5. Sistema de Tipos

### 5.1 Tipagem Forte

Axiom++ implementa **tipagem forte estática** com inferência de tipos. Todos os tipos são verificados em tempo de compilação, eliminando erros de tipo em runtime na maioria dos casos.

Características:
- Inferência de tipos com `auto`/`let`
- Tipos explícitos requeridos em interfaces públicas
- Verificação de tipos em todas as operações
- Coerção apenas onde semanticamente correta
- Tipos não podem ser implicitamente convertidos

### 5.2 Tipos Primitivos

```
Inteiros com sinal:
  i8, i16, i32, i64, i128, isize

Inteiros sem sinal:
  u8, u16, u32, u64, u128, usize

Ponto flutuante:
  f32, f32 (IEEE 754)
  f64, f64 (IEEE 754 double)

Booleanos:
  bool (true/false)

Caracteres:
  char (UTF-8)
  rune (UTF-32, para codepoints)

String:
  string (UTF-8, immutable)
  String (heap-allocated, mutable)

Especial:
  void        // Sem retorno
  never       // Função que nunca retorna
  any         // Tipo dinâmico
  unknown     // Tipo desconhecido
  never       // Tipo bottom
```

### 5.3 Tipos Compostos

#### Arrays
```axiom
let fixed: [i32; 5] = [1, 2, 3, 4, 5];
let inferred = [1, 2, 3, 4, 5];  // [i32; 5]
```

#### Slices
```axiom
let slice: []i32 = &array[1..4];
```

#### Tuplas
```axiom
let point: (f64, f64) = (10.0, 20.0);
let (x, y) = point;
```

#### Option (?T)
```axiom
let opt: ?i32 = Some(42);
let value = opt.unwrap_or(0);
if let Some(v) = opt {
    Console.println(v.to_string());
}
```

#### Result<T, E>
```axiom
let result: Result<i32, String> = Ok(42);
match result {
    Ok(v) => Console.println(v.to_string()),
    Err(e) => Console.println(e)
}
```

### 5.4 Genéricos

```axiom
class Box<T> {
    value: T;
    
    pub fn new(value: T) -> Self {
        Self { value }
    }
    
    pub fn get(&self) -> &T {
        &self.value
    }
    
    pub fn map<U>(self, f: Fn(T) -> U) -> Box<U> {
        Box::new(f(self.value))
    }
}

// Constraints com where
interface Container<T> {
    fn len() -> usize;
    fn is_empty() -> bool;
}

class List<T> where T: Clone {
    fn clone_all(&self) -> List<T> {
        // ...
    }
}

// Multiple bounds
fn process<T>(item: T) -> String 
    where T: Clone + Display + Debug 
{
    // ...
}
```

### 5.5 Imutabilidade

```axiom
// Imutável por padrão
let x = 5;           // i32, imutável
let s = "hello";     // &str, imutável

// Mutável explicitamente
let mut y = 5;       // i32, mutável

// Referências
let ref z: &i32 = &x;      // referência imutável
let ref mut w: &mut i32;   // referência mutável

// Ownership
let owned = String::new("hello");
let moved = owned;  // 'owned' movido, não pode mais ser usado

// Copy (tipos primitivos)
let a = 5;
let b = a;  // Copy, ambos podem ser usados

// Clone
let cloned = owned.clone();  // Cópia profunda
```

### 5.6 Modelo de Ownership

Axiom++ implementa um modelo de ownership com regras claras:

1. **Cada valor tem um único dono** (owner)
2. **O valor pode ter referências imutáveis** (&T) - múltiplas permitidas
3. **Ou uma referência mutável** (&mut T) - apenas uma
4. **Referências não podem outlive o valor original**
5. **Valores podem ser movidos** (move semantics)
6. **Tipos podem implementar Copy** para cópia trivial

```axiom
fn take_ownership(s: String) -> void {
    Console.println(s);
}  // s é dropado aqui

fn borrow_immutable(s: &String) -> usize {
    s.len()
}

fn borrow_mutable(s: &mut String) -> void {
    s.push_str(" world");
}

fn main() -> void {
    let s1 = String::new("hello");  // s1 é owner
    take_ownership(s1);             // s1 movido, agora inválido
    
    let s2 = String::new("hello");
    let len = borrow_immutable(&s2);  // s2 ainda válido
    
    let mut s3 = String::new("hello");
    borrow_mutable(&mut s3);           // s3 modificado
}
```

### 5.7 Segurança de Memória

#### Modo Safe
No modo `safe`, o compilador garante:
- Memory safety (no dangling pointers)
- No data races
- No use-after-free
- No double-free
- Bounds checking em arrays
- Null safety com Option

```axiom
safe fn process_data(data: &[i32]) -> i32 {
    // Garantias de segurança ativas
    let first = data.get(0).unwrap_or(0);
    // Bounds checking automático
}
```

#### Modo Unsafe
Código `unsafe` desabilita verificações quando necessário:

```axiom
unsafe fn raw_pointer_operations() -> void {
    let mut value = 42;
    
    // Raw pointers bypassing borrow checker
    let ptr = &mut value as *mut i32;
    
    // Dereferenciamento raw
    *ptr = 100;
    
    // Chamadas a funções unsafe externas
    external_library_function();
    
    // Implementação de traits unsafe
}

// Traits unsafes
unsafe trait Trusted {
    fn process_unchecked(data: *mut u8) -> void;
}
```

---

## 6. Modelo de Concorrência

### 6.1 Arquitetura

Axiom++ adota um **modelo híbrido** que combina:

- **Threads nativas** (via pthreads/ std::thread)
- **Actor model** para estado compartilhado
- **Async/await** para I/O não-bloqueante
- **Futures** para composição assíncrona
- **Channels** para comunicação entre threads

### 6.2 Threads

```axiom
// Thread simples
let handle = thread::spawn(|| {
    for i in 0..10 {
        Console.println("Thread: " + i.to_string());
    }
});

handle.join();

// Thread com dados
let data = Arc::new(Mutex::new(0i32));

let handle1 = thread::spawn({
    let data = Arc::clone(&data);
    move || {
        let mut guard = data.lock();
        *guard += 1;
    }
});
```

### 6.3 Actor Model

```axiom
// Actor - estado isolado com mensagens
actor Counter {
    count: i32;
    
    pub fn new() -> Self {
        Self { count: 0 }
    }
    
    // Mensagem: incrementa
    pub fn increment(&mut self, amount: i32) -> i32 {
        self.count += amount;
        self.count
    }
    
    // Mensagem: decrementa
    pub fn decrement(&mut self, amount: i32) -> i32 {
        self.count -= amount;
        self.count
    }
    
    // Mensagem: obtém valor
    pub fn get()        self.count
 -> i32 {
    }
}

fn actor_example() -> void {
    let counter = spawn Counter::new();
    
    // Envio de mensagens
    counter.increment(5).await;
    counter.decrement(2).await;
    let value = counter.get().await;
}
```

### 6.4 Async/Await

```axiom
async fn fetch_user(id: u64) -> Result<User, Error> {
    let response = await database.query(
        "SELECT * FROM users WHERE id = ?", 
        id
    )?;
    
    Ok(User::from_row(response))
}

async fn fetch_all_users() -> Result<Vec<User>, Error> {
    // Parallel async operations
    let futures = (1..100).map(fetch_user);
    let results = await futures::join_all(futures);
    
    results.into_iter()
        .filter_map(|r| r.ok())
        .collect()
}

fn main() -> void {
    let runtime = Runtime::new();
    runtime.block_on(async {
        let user = await fetch_user(1);
        Console.println(user.name);
    });
}
```

### 6.5 Channels

```axiom
fn producer_consumer() -> void {
    let (tx, rx) = Channel::new<String>(10);  // Buffered
    
    // Producer
    spawn || {
        for i in 0..100 {
            tx.send("Message " + i.to_string());
        }
        drop(tx);  // Close sender
    };
    
    // Consumer
    while let Ok(msg) = rx.recv() {
        Console.println(msg);
    }
}

// Select para múltiplos channels
fn multi_channel() -> void {
    let (tx1, rx1) = Channel::new();
    let (tx2, rx2) = Channel::new();
    
    loop {
        select! {
            msg = rx1.recv() => {
                Console.println("Channel 1: " + msg);
            }
            msg = rx2.recv() => {
                Console.println("Channel 2: " + msg);
            }
            default(timeout(100ms)) => {
                Console.println("Timeout");
            }
        }
    }
}
```

### 6.6 Futuros e Promises

```axiom
fn future_example() -> void {
    let future = async {
        let a = async_compute_a().await;
        let b = async_compute_b().await;
        a + b
    };
    
    let result = Runtime::new().block_on(future);
}

fn composed_futures() -> void {
    let f1 = async_load_file("a.txt");
    let f2 = async_load_file("b.txt");
    
    // and_then: chaining
    let combined = f1.join(f2)
        .map(|(a, b)| a + b)
        .and_then(|sum| async_process(sum));
    
    // or_else: error handling
    let fallback = combined.or_else(|_| async { 0 });
}
```

### 6.7 Zero-Cost Abstractions

```axiom
// Iterator que não aloca em runtime
fn sum_even(numbers: &[i32]) -> i32 {
    numbers
        .iter()                    // Zero-cost iterator
        .filter(|&&x| x % 2 == 0)  // Inline em compilação
        .map(|&&x| x)              // Sem alocação
        .sum()                     // Loop otimizado
}

// O compilador gera código equivalente a:
// fn sum_even(numbers: &[i32]) -> i32 {
//     let mut sum = 0;
//     for i in 0..numbers.len() {
//         if numbers[i] % 2 == 0 {
//             sum += numbers[i];
//         }
//     }
//     sum
// }
```

---

## 7. CLI Oficial

### 7.1 Visão Geral

A CLI `axiom` é a ferramenta oficial para desenvolvimento em Axiom++. Escrita em Rust para performance e portabilidade, fornece comandos para criação, compilação, execução e gerenciamento de projetos.

### 7.2 Instalação

```bash
# Via cargo (desenvolvimento)
$ cargo install axiom-cli

# Via script
$ curl -fsSL https://get.axiomlang.org | sh

# Via package manager
$ brew install axiom      # macOS
$ apt install axiom       # Linux
$ choco install axiom     # Windows
```

### 7.3 Comandos Oficiais

#### `axiom new <name>`

Cria um novo projeto Axiom++ com estrutura padrão.

```bash
$ axiom new my_project
Created: my_project/
├── src/
│   └── main.axpp
├── tests/
│   └── main_test.axpp
├── axiom.json
├── .gitignore
└── README.md
```

Opções:
```
-n, --name <name>         Nome do projeto
-t, --template <template> Template (app|lib|contract)
    --force               Sobrescrever existente
```

#### `axiom init`

Inicializa projeto no diretório atual.

```bash
$ axiom init
Project name: my_project
Version: 0.1.0
Author: Your Name
License: MIT
Created: axiom.json
```

#### `axiom build`

Compila o projeto para executável.

```bash
$ axiom build                    # Debug build
$ axiom build --release          # Release build
$ axiom build -O3                # Maximum optimization
$ axiom build --emit-llvm         # Output LLVM IR
$ axiom build --emit-cpp         # Output transpiled C++
$ axiom build -o output_name     # Custom output name
```

Opções:
```
-r, --release           Release build com otimizações
-O<level>               Nível de otimização (0-3, s, z)
--target <triple>       Target cross-compilation
--emit-llvm             Emitir LLVM IR
--emit-cpp              Emitir código C++ gerado
-o, --output <file>     Nome do executável de saída
--verbose               Output detalhado
--jobs <n>              Número de jobs paralelos
```

#### `axiom run`

Compila e executa o programa.

```bash
$ axiom run
$ axiom run --release
$ axiom run -- arg1 arg2  # Passa argumentos ao programa
```

#### `axiom test`

Executa testes do projeto.

```bash
$ axiom test                 # Todos os testes
$ axiom test --release       # Testes em modo release
$ axiom test --verbose       # Output detalhado
$ axiom test <pattern>       # Filtrar testes
```

#### `axiom bench`

Executa benchmarks.

```bash
$ axiom bench
$ axiom bench --profile      # CPU profiling
$ axiom bench --memory       # Memory profiling
```

#### `axiom clean`

Limpa artefatos de build.

```bash
$ axiom clean                # Limpa build/
$ axiom clean --all          # Limpa tudo incluindo cache
```

#### `axiom analyze`

Analisa o código para complexidade, contratos e estilo.

```bash
$ axiom analyze
$ axiom analyze --complexity    # Analisa anotações Big-O
$ axiom analyze --contracts     # Verifica contratos
$ axiom analyze --style         # Análise de estilo
$ axiom analyze --all           # Análise completa
```

Saída de exemplo:
```
Analyzing src/main.axpp...
Complexity Analysis:
  ✓ bubble_sort: O(n²) at line 15
  ✓ merge_sort: O(n log n) at line 23
  ✗ invalid_annotation: O(x) at line 45 (INVALID)

Contract Verification:
  ✓ UserService.create: requires satisfied
  ✗ BankAccount.withdraw: ensures violated at line 78
```

#### `axiom fmt`

Formata o código automaticamente.

```bash
$ axiom fmt                    # Formata código
$ axiom fmt --check            # Verifica formatação
$ axiom fmt --config <file>    # Configuração customizada
```

#### `axiom lint`

Analisa problemas de código.

```bash
$ axiom lint
$ axiom lint --fix             # Tenta corrigir automaticamente
$ axiom lint --severity error  # Apenas erros
```

#### `axiom package`

Gerenciamento de pacotes.

```bash
$ axiom package init           # Inicializa package.json
$ axiom package install <pkg> # Instala dependência
$ axiom package update         # Atualiza dependências
$ axiom package remove <pkg>   # Remove dependência
$ axiom package publish        # Publica no registry
$ axiom package search <term> # Busca pacotes
```

#### `axiom doc`

Gera documentação.

```bash
$ axiom doc                    # Gera documentação
$ axiom doc --serve            # Servidor local
$ axiom doc --open             # Abre no browser
```

#### `axiom version`

Mostra versão.

```bash
$ axiom version
axiom 1.0.0 (2026-02-17)
LLVM 15.0.0
Target: x86_64-apple-darwin
```

### 7.4 Arquivo de Configuração (axiom.json)

```json
{
  "name": "my-project",
  "version": "1.0.0",
  "edition": "2026",
  "authors": ["Author Name <email@example.com>"],
  "license": "MIT",
  
  "targets": ["x86_64-apple-darwin", "aarch64-apple-darwin"],
  
  "dependencies": {
    "std": "1.0.0",
    "http": "2.0.0",
    "json": "1.5.0"
  },
  
  "devDependencies": {
    "testing": "1.0.0"
  },
  
  "build": {
    "out_dir": "build",
    "optimization": 3,
    "lto": true
  },
  
  "features": {
    "debug": ["std/debug"],
    "unsafe": true
  }
}
```

---

## 8. Arquitetura do Compilador

### 8.1 Visão Geral

O compilador Axiom++ é uma ferramenta complexa escrita em C++20 que utiliza a infraestrutura LLVM para geração de código. A arquitetura segue o padrão clássico de compilador com passes de análise e síntese.

### 8.2 Pipeline de Compilação

```
┌─────────────────────────────────────────────────────────────────────┐
│                         AXIOM++ COMPILER                           │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  ┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐     │
│  │  SOURCE  │───▶│  LEXER   │───▶│  PARSER  │───▶│   AST    │     │
│  │ (.axpp)  │    │Tokenizer │    │Recursive │    │ Builder  │     │
│  └──────────┘    └──────────┘    │ Descent  │    └────┬─────┘     │
│                                  └──────────┘          │           │
│                                                            │           │
│  ┌──────────┐    ┌──────────┐    ┌──────────┐             ▼           │
│  │ LINKER   │◀───│  OPTIM   │◀───│   LLVM   │◀───│ SEMANTIC │     │
│  │  (lld)   │    │  (opt)   │    │    IR    │    │ Analyzer │     │
│  └────┬─────┘    └────┬─────┘    └────┬─────┘    └────┬─────┘     │
│       │              │              │              │              │
│       ▼              ▼              ▼              ▼              │
│  ┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐     │
│  │BINARY    │    │  Target  │    │   Code   │    │  Type    │     │
│  │(ELF/PE/  │    │  Code   │    │  Gen     │    │ Checker  │     │
│  │  Mach-O) │    │  Gen    │    │          │    │          │     │
│  └──────────┘    └──────────┘    └──────────┘    └──────────┘     │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

### 8.3 Componentes do Compilador

#### 8.3.1 Lexer (Análise Léxica)

Responsável por converter o código fonte em tokens.

**Arquitetura:**
```
Lexer.h/cpp
├── Token.h (definições de tokens)
├── TokenType (enum com todos os tipos)
├── Location (posição no código)
└── Keywords.h (palavras reservadas)
```

**Tokens suportados:**
- Literais: integer, float, string, char, boolean
- Identificadores: names, keywords
- Operadores: arithmetic, logical, bitwise, comparison
- Símbolos: braces, parentheses, brackets, punctuation
- Comentários: line, block
- Pragma: @annotations

**Implementação:**
```cpp
class Lexer {
private:
    SourceManager& SM;
    const char* BufferStart;
    const char* BufferEnd;
    const char* CurrentPtr;
    Location CurLoc;
    
public:
    std::vector<Token> tokenize();
    Token nextToken();
    void skipWhitespace();
    void skipComments();
};
```

#### 8.3.2 Parser (Análise Sintática)

Converte tokens em Abstract Syntax Tree (AST).

**Arquitetura:**
```
Parser.h/cpp
├── ASTBuilder.cpp
├── Nodes/
│   ├── ASTNode (base)
│   ├── ModuleNode
│   ├── ClassNode
│   ├── InterfaceNode
│   ├── MethodNode
│   ├── FieldNode
│   ├── ExpressionNode (derivados)
│   └── StatementNode (derivados)
```

**Tipos de nós AST:**
```cpp
// Base
class ASTNode {
    Location Loc;
    NodeKind Kind;
};

// Declarações
class ModuleDeclNode : public ASTNode { ... }
class ClassDeclNode : public ASTNode { ... }
class InterfaceDeclNode : public ASTNode { ... }
class FunctionDeclNode : public ASTNode { ... }
class FieldDeclNode : public ASTNode { ... }

// Expressões
class IdentifierExpr : public ExprNode { ... }
class BinaryExpr : public ExprNode { ... }
class CallExpr : public ExprNode { ... }
class LambdaExpr : public ExprNode { ... }
class NewExpr : public ExprNode { ... }

// Statements
class IfStmt : public StmtNode { ... }
class WhileStmt : public StmtNode { ... }
class ForStmt : public StmtNode { ... }
class ReturnStmt : public StmtNode { ... }
class MatchStmt : public StmtNode { ... }
```

**Gramática (resumo EBNF):**
```ebnf
program         ::= module_decl* import_decl* top_level_decl*

module_decl     ::= 'module' identifier ('.' identifier)* ';'

import_decl     ::= 'import' identifier ('.' identifier)* ('as' identifier)? ';'

class_decl      ::= 'class' identifier 
                    ('extends' type)?
                    ('implements' type_list)?
                    '{' member_list '}'

member_list     ::= (field | method | constructor | contract)*

method          ::= ('public' | 'private' | 'protected')?
                    ('static' | 'virtual' | 'override')*
                    type identifier '(' params? ')' 
                    contract_spec? 
                    block

expr            ::= assignment_expr

assignment_expr ::= unary_expr (('=' | '+=' | '-=' | '*=' | '/=') assignment_expr)?

logical_or_expr ::= logical_and_expr ('or' logical_and_expr)*

unary_expr      ::= ('not' | '-' | '*' | '&' | '&&')* primary_expr

primary_expr    ::= identifier 
                  | literal 
                  | '(' expr ')' 
                  | lambda_expr
                  | new_expr
                  | call_expr
                  | member_expr
```

#### 8.3.3 Semantic Analysis (Análise Semântica)

Verifica significado e aplica regras de tipo.

**Componentes:**
```
SemanticAnalyzer.h/cpp
├── TypeSystem/
│   ├── Type.h
│   ├── TypeContext.h
│   └── TypePrinter.h
├── Resolver/
│   ├── ScopeResolver.h
│   └── SymbolResolver.h
└── Checker/
    ├── TypeChecker.h
    ├── ContractChecker.h
    └── AccessChecker.h
```

**Responsabilidades:**
1. **Resolução de símbolos**: Mapeia nomes a declarações
2. **Type checking**: Verifica compatibilidade de tipos
3. **Verificação de escopo**: Regras de visibilidade
4. **Verificação de contratos**: requires, ensures, invariant
5. **Verificação de anotações**: @complexity validation
6. **Herança**: Verifica overrides corretos

**Type System:**
```cpp
class Type {
public:
    enum TypeKind {
        TK_Void, TK_Bool, TK_Int, TK_Float, TK_String,
        TK_Array, TK_Slice, TK_Pointer, TK_Reference,
        TK_Function, TK_Class, TK_Interface, TK_Trait,
        TK_Enum, TK_Struct, TK_Generic, TK_Option, TK_Result
    };
    
    TypeKind Kind;
    std::string Name;
    std::vector<Type*> TypeParams;
    std::vector<std::pair<std::string, Type*>> Fields;
    std::vector<FunctionSignature*> Methods;
    
    bool isReference() const;
    bool isNullable() const;
    bool isPrimitive() const;
    bool implements(Type* interface) const;
};
```

#### 8.3.4 LLVM Code Generation

Gera código LLVM IR a partir da AST validada.

**Arquitetura:**
```
Codegen/
├── LLVMBackend.h/cpp
├── CodeGenVisitor.h/cpp
├── TypeConverter.h
├── ABIHandler.h
└── Optimizer.h
```

**Pipeline:**
1. **AST → LLVM IR**: CodeGenVisitor percorre AST
2. **IR → Optimized IR**: LLVM optimization passes
3. **IR → Target Code**: LLVM target code generation
4. **Target → Binary**: Linker integration

**Exemplo de CodeGen:**
```cpp
class CodeGenVisitor : public ASTVisitor {
private:
    LLVMContext& Ctx;
    IRBuilder<>& Builder;
    std::map<std::string, AllocaInst*> NamedValues;
    std::unique_ptr<Module> Mod;
    
public:
    Value* visitClassDecl(ClassDeclNode* node);
    Value* visitMethod(MethodDeclNode* node);
    Value* visitBinaryExpr(BinaryExprNode* node);
    Value* visitCallExpr(CallExprNode* node);
    Value* visitIfExpr(IfExprNode* node);
    // ... outros visits
};
```

#### 8.3.5 Integração com LLVM

**Versão LLVM mínima:** 15.0  
**Features LLVM utilizados:**
- JIT compilation (para `axiom run`)
- AOT compilation (para `axiom build`)
- LTO (Link Time Optimization)
- Target-specific code generation
- Polly (loop optimizations)
- SCEV (scalar evolution)

**Targets suportados:**
- x86_64 (Linux, macOS, Windows)
- AArch64 (Apple Silicon, ARM64 Linux)
- ARM32 (embedded)
- WebAssembly (via LLVM)

### 8.4 Build System

O compilador utiliza CMake para construção:

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(AxiomCompiler VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(LLVM 15 REQUIRED CONFIG)
include_directories(${LLVM_INCLUDE_DIRS})
add_definitions(${LLVM_DEFINITIONS})

add_subdirectory(src)
add_subdirectory(tests)
```

---

## 9. Estratégia de Geração de Executáveis

### 9.1 Visão Geral do Pipeline

Axiom++ gera executáveis nativos através de múltiplos estágios:

```
.axpp Source
     │
     ▼
┌─────────────┐
│  COMPILADOR │  Lexer → Parser → Semantic → Codegen
│  AXIOM++    │  → LLVM IR
└──────┬──────┘
       │ .ll / .bc
       ▼
┌─────────────┐
│  OPTIMIZER  │  -O3, -Os, -Oz, LTO, Polly
│  (LLVM)     │  → Optimized IR
└──────┬──────┘
       │
       ▼
┌─────────────┐
│ CODEGEN     │  x86_64, ARM64, WASM...
│ (LLVMTarget)│  → Assembly / Object
└──────┬──────┘
       │ .o
       ▼
┌─────────────┐
│  LINKER     │  Static / Dynamic
│  (lld)      │  → Executable / DSO
└─────────────┘
       │
       ▼
   Executável
```

### 9.2 Estágios de Geração

#### Estágio 1: Lexer + Parser + Semantic

Código fonte .axpp → AST validada semanticamente

```bash
$ axiom build --emit-ast main.axpp
Output: build/main.ast (JSON)
```

#### Estágio 2: CodeGen

AST → LLVM IR

```bash
$ axiom build --emit-llvm main.axpp
Output: build/main.ll
```

Exemplo de IR gerado:
```llvm
; Generated by Axiom++ Compiler 1.0
; Module: hello_world

define i32 @HelloWorld_main() {
entry:
  %call = call void @_ZN5io8Console9printlnEPCc()
  ret i32 0
}

declare void @_ZN5io8Console9printlnEPCc(ptr)
```

#### Estágio 3: Otimização

LLVM IR otimizado com passes selecionados:

**Otimizações aplicadas:**
- Inlining (always inline, inline threshold)
- Loop unrolling
- Loop vectorization
- Dead code elimination
- Constant folding
- Mem2reg
- GVN
- SROA
- Tail call optimization

```bash
$ axiom build --release -O3 main.axpp
# Aplica: -O3 optimizations + LTO
```

#### Estágio 4: Code Generation

LLVM IR → Código de máquina específico para target:

```bash
$ axiom build --target x86_64-apple-darwin main.axpp
$ axiom build --target aarch64-apple-darwin main.axpp
$ axiom build --target x86_64-pc-linux-gnu main.axpp
```

#### Estágio 5: Linking

Objetos → Executável final

**Linkagem estática:**
```bash
$ axiom build --static
# Linked statically with libc++, libunwind, etc.
# Result: Portable single executable
```

**Linkagem dinâmica:**
```bash
$ axiom build --dynamic
# Linked against system libraries
# Result: Smaller binary, requires runtime
```

### 9.3 Estratégias de Otimização

#### Release Build (-O3)

```
Passes applied:
  - inline
  - loop-unroll
  - loop-vectorize
  - gvn
  - sccp
  - dce
  - mem2reg
  - sroa
  - instcombine
  - tailcallelim
  - simplifycfg
```

#### Size Optimization (-Oz)

```
- inline (threshold reduced)
- loop-unroll (partial only)
- gvn
- dce
- sroa
- instcombine (limited)
```

#### Link Time Optimization (LTO)

```bash
$ axiom build --release -O3 --lto
# Whole-program optimization across compilation units
```

### 9.4 Cross-Compilation

Targets suportados:

| Target | OS | Arch | Status |
|--------|-----|------|--------|
| x86_64-apple-darwin | macOS | x86_64 | ✓ |
| aarch64-apple-darwin | macOS | ARM64 | ✓ |
| x86_64-pc-linux-gnu | Linux | x86_64 | ✓ |
| aarch64-unknown-linux-gnu | Linux | ARM64 | ✓ |
| x86_64-pc-windows-msvc | Windows | x86_64 | ✓ |
| wasm32-unknown-unknown | WebAssembly | 32-bit | ✓ |
| thumbv7em-none-eabihf | Embedded | ARM | ✓ |

```bash
# Cross-compile para Linux
$ axiom build --target x86_64-pc-linux-gnu -o app_linux

# Cross-compile para Windows
$ axiom build --target x86_64-pc-windows-msvc -o app.exe

# Cross-compile para WebAssembly
$ axiom build --target wasm32-unknown-unknown -o app.wasm
```

### 9.5 Formatos de Saída

| Formato | Extensão | Descrição |
|---------|----------|-----------|
| Executável | .exe (Windows), none (Unix) | Binário nativo |
| Biblioteca estática | .a | Arquivo de objeto estático |
| Biblioteca dinâmica | .so (Linux), .dylib (macOS), .dll (Windows) | Biblioteca compartilhada |
| WebAssembly | .wasm | Bytecode para browser/embedder |
| LLVM IR | .ll | Código intermediário legível |
| LLVM Bitcode | .bc | Código intermediário binário |
| Assembly | .s | Código assembly textual |
| Código C++ | .cpp | Código C++ transpilado |

---

## 10. Gerenciador de Pacotes

### 10.1 Visão Geral

O sistema de pacotes Axiom++ (`axpkg`) é integrado à CLI e fornece versionamento semântico, resolução de dependências e publicação de pacotes.

### 10.2 Conceitos Fundamentais

- **Package**: Unidade de distribuição (biblioteca ou aplicação)
- **Version**: SemVer (MAJOR.MINOR.PATCH)
- **Registry**: Repositório central de pacotes
- **Lockfile**: Lock de versões reproduzível
- **Workspace**: Monorepo para múltiplos pacotes

### 10.3 Versionamento Semântico

```
Versão: 1.2.3
        │ │ └── PATCH: Bug fixes compatíveis
        │ └──── MINOR: Novas funcionalidades compatíveis
        └────── MAJOR: Mudanças incompatíveis

Pré-releases: 1.0.0-alpha, 1.0.0-beta.1, 1.0.0-rc.1
Build metadata: 1.0.0+20260217
```

### 10.4 arquivo de Pacote (axpkg.json)

```json
{
  "name": "@org/package-name",
  "version": "1.2.3",
  "description": "Package description",
  "authors": ["Author <email@example.com>"],
  "license": "MIT",
  "repository": "https://github.com/org/package",
  "homepage": "https://package.docs.io",
  
  "keywords": ["algorithm", "sorting", "data"],
  "categories": ["algorithms", "data-structures"],
  
  "targets": ["x86_64", "aarch64"],
  "edition": "2026",
  
  "dependencies": {
    "std": "^1.0.0",
    "collections": ">=2.0.0 <3.0.0",
    "json": "^1.5.0"
  },
  
  "devDependencies": {
    "testing": "^1.0.0"
  },
  
  "scripts": {
    "build": "axiom build --release",
    "test": "axiom test",
    "prepublish": "axiom test && axiom build"
  },
  
  "exports": {
    ".": "src/lib.axpp",
    "./submodule": "src/sub.axpp"
  }
}
```

### 10.5 Resolução de Dependências

**Algoritmo:** Version matching com preference para:
1. Exact matches
2. Compatible releases (^)
3. Greater than or equal (>=)
4. Range matching

**Processo:**
```
1. Parse axpkg.json dependencies
2. Query registry for all matches
3. Apply semver rules to find best version
4. Resolve transitive dependencies
5. Generate lockfile with exact versions
```

### 10.6 Lockfile (axpkg.lock)

```json
{
  "version": 1,
  "packages": {
    "std@1.0.0": {
      "version": "1.0.0",
      "resolved": "https://registry.axiomlang.org/std-1.0.0.axpkg",
      "integrity": "sha256-abc123..."
    },
    "collections@2.3.1": {
      "version": "2.3.1",
      "resolved": "https://registry.axiomlang.org/collections-2.3.1.axpkg",
      "integrity": "sha256-def456...",
      "dependencies": {
        "std": ">=1.0.0"
      }
    }
  }
}
```

### 10.7 Comandos de Pacote

```bash
# Inicializar pacote
$ axiom package init
$ axiom package init --template lib

# Instalar dependências
$ axiom package install
$ axiom package install <package>
$ axiom package install <package>@1.2.3

# Atualizar dependências
$ axiom package update
$ axiom package update <package>

# Remover dependência
$ axiom package remove <package>

# Publicar pacote
$ axiom package publish
$ axiom package publish --dry-run

# Buscar pacotes
$ axiom package search json
$ axiom package search --category algorithms

# Info do pacote
$ axiom package info std

# Listar instalados
$ axiom package list
$ axiom package list --outdated
```

### 10.8 Registry

**URL padrão:** https://registry.axiomlang.org

**Operações:**
- `PUT /publish`: Publicar pacote
- `GET /<name>`: Info do pacote
- `GET /<name>/versions`: Listar versões
- `GET /<name>/<version>/download`: Download

---

## 11. Comparação Técnica

### 11.1 Comparação com C++

| Aspecto | Axiom++ | C++ | Vantagem |
|---------|---------|-----|----------|
| **Segurança de memória** | Safe mode opcional | ❌ | Axiom++ |
| **Contratos** | Nativos | ❌ | Axiom++ |
| **Anotações Big-O** | @complexity | ❌ | Axiom++ |
| **DI nativa** | @inject | ❌ | Axiom++ |
| **Herbicide** | Option<T> | nullptr | Axiom++ |
| **Módulos** | Native | modules (C++20) | Empate |
| **Genéricos** | Templates | Templates | Empate |
| **Performance** | LLVM | LLVM/Clang | Empate |
| **Herança múltipla** | Interfaces | Múltipla | Empate |
| **Coroutines** | async/await | C++20 coro | Axiom++ |
| **Metaprogramação** | Macros | Templates | C++ |

**Quando Axiom++ é superior:**
- Aplicações onde contratos são importantes
- Código que requer verificação de complexidade
- Projetam deos que benefici DI
-代码 onde null safety é crítico

**Quando C++ é superior:**
- Código que requer full control (embedded, kernels)
- Projetos com constraints de binary size extremos
- Ecossistemas C++ existentes

### 11.2 Comparação com Rust

| Aspecto | Axiom++ | Rust | Vantagem |
|---------|---------|-----|----------|
| **Curva de aprendizado** | Moderada | Alta | Axiom++ |
| **Borrow checker** | Opcional (safe mode) | Obrigatório | Axiom++ |
| **Sintaxe** | Similar C++ | Diferente | Empate |
| **Performance** | LLVM | LLVM/MIR | Empate |
| **Contratos** | Nativos | Por libs | Axiom++ |
| **Anotações Big-O** | @complexity | ❌ | Axiom++ |
| **Interfaces** | trait objects | trait objects | Empate |
| **async/await** | Sim | Sim | Empate |
| **Cargo equivalente** | axiom | cargo | Empate |
| **FFI** | C++ interop | FFI | Axiom++ |

**Quando Axiom++ é superior:**
- Times com background C++
- Projetos que precisam de herança
- Quando contratos são requisitos
- Migração de código C++

**Quando Rust é superior:**
- Segurança absoluta é prioridade
- Sistemas embarcados
- Quando borrow checker é desejável

### 11.3 Comparação com Go

| Aspecto | Axiom++ | Go | Vantagem |
|---------|---------|-----|----------|
| **Orientação a objetos** | Full OOP | Limitado | Axiom++ |
| **Genéricos** | Templates | Limited (2.0) | Axiom++ |
| **Performance** | LLVM (AOT) | gc | Axiom++ |
| **Contratos** | Nativos | ❌ | Axiom++ |
| **Anotações Big-O** | @complexity | ❌ | Axiom++ |
| **Herança** | Sim | ❌ | Axiom++ |
| **Goroutines** | Actor model | goroutines | Go |
| **GC** | Opcional | Sim | Empate |
| **Simplicidade** | Moderada | Alta | Go |

**Quando Axiom++ é superior:**
- Aplicações de alto desempenho
- Código Orientado a Objetos
- Projetos com requisitos de complexidade
- Quando genéricos avançados são necessários

**Quando Go é superior:**
- Simplicidade é prioridade
- Microserviços
- Desenvolvimento rápido

### 11.4 Tabela Comparativa Resumo

| Feature | Axiom++ | C++ | Rust | Go |
|---------|---------|-----|------|-----|
| Safe mode | ✓ | ✗ | ✓ | ✗ |
| Contratos | ✓ | ✗ | ✗ | ✗ |
| @complexity | ✓ | ✗ | ✗ | ✗ |
| DI nativa | ✓ | ✗ | ✗ | ✗ |
| Módulos | ✓ | ✓ | ✓ | ✓ |
| Genéricos | ✓ | ✓ | ✓ | 2.0 |
| Herança | ✓ | ✓ | ✗ | ✗ |
| async/await | ✓ | 20 | ✓ | ✓ |
| Actors | ✓ | ✗ | ✓ | ✓ |
| Null safety | ✓ | ✗ | ✓ | ✗ |
| LLVM backend | ✓ | ✓ | ✓ | ✗ |
| Cross-compile | ✓ | ✓ | ✓ | Limited |

---

## 12. Roadmap Oficial

### 12.1 Versão 0.1 - "Foundation"

**Data alvo:** Q3 2026  
**Status:** Planejado

**Funcionalidades:**
- [x] Lexer com todas as palavras reservadas
- [x] Parser básico para classes e funções
- [x] AST builder
- [x] Geração de executável simples (Hello World)
- [x] CLI básica (new, build, run)
- [x] Suporte a tipos primitivos

### 12.2 Versão 0.5 - "Core Features"

**Data alvo:** Q1 2027  
**Status:** Planejado

**Funcionalidades:**
- [ ] Sistema de tipos completo
- [ ] Herança de classes
- [ ] Interfaces/contracts
- [ ] Genéricos básicos
- [ ] Ownership e borrowing
- [ ] Modo safe/unsafe
- [ ] Exceptions

### 12.3 Versão 1.0 - "Production Ready"

**Data alvo:** Q4 2027  
**Status:** Planejado

**Funcionalidades:**
- [ ] Sistema de contratos completo
- [ ] Anotações @complexity
- [ ] Injeção de dependência
- [ ] Módulos e imports
- [ ] Concurrent (threads, async)
- [ ] Standard library completa
- [ ] Package manager
- [ ] Análise de complexidade
- [ ] Cross-compilation
- [ ] Documentação completa

### 12.4 Versão Futura (v2.0+)

**Planejado:**
- Metaprogramação avançada
- Compilação incremental
- IDE integrations (VSCode, CLion)
- Debugger nativo
- Formatter oficial
- LSP server
- WebAssembly targeting
- Embedded targets
- REPL

### 12.5 Ecossistema

**Planejado para v1.0:**

| Componente | Status |
|------------|--------|
| axiom (CLI) | v0.1 |
| axiomc (Compiler) | v0.1 |
| stdlib | Parcial |
| axpkg (Registry) | Planejado |
| Documentation | Planejado |
| VSCode Extension | Planejado |
| LSP Server | Planejado |

### 12.6 Marketplace

O marketplace Axiom++ incluirá:

- Bibliotecas oficiais
- Frameworks de terceiros
- Templates de projetos
- Ferramentas de análise
- Integrações com CI/CD

**Categorias planejadas:**
- Web frameworks
- Database drivers
- Cryptography
- Networking
- Graphics
- Scientific computing
- Embedded
- Testing

---

## Agradecimentos

A Axiom++ é inspirada nas contribuições de:
- C++ (Bjarne Stroustrup)
- Rust (Graydon Hoare)
- Go (Robert Griesemer, Rob Pike, Ken Thompson)
- Swift (Apple)
- TypeScript (Microsoft)

---

**Nota:** Este documento descreve o design pretendido da linguagem Axiom++. Implementação real pode variar baseada em feedback e restrições técnicas.

*Documento gerado em Fevereiro 2026*
