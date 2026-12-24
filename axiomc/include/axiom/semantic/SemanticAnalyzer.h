#ifndef AXIOM_SEMANTIC_ANALYZER_H
#define AXIOM_SEMANTIC_ANALYZER_H

#include "parser/AST.h"
#include "lexer/Token.h"
#include <memory>
#include <vector>
#include <string>
#include <unordered_map>
#include <optional>

namespace axiom {

class Symbol;
class TypeSymbol;
class FunctionSymbol;
class VariableSymbol;
class Scope;

enum class SymbolKind {
    Module,
    Class,
    Interface,
    Function,
    Method,
    Field,
    Parameter,
    Variable,
    Type,
    Enum,
    EnumCase,
    Trait,
    ModuleAlias
};

enum class AccessModifier {
    Public,
    Private,
    Protected
};

class Symbol {
public:
    std::string Name;
    SymbolKind Kind;
    Location Location;
    std::shared_ptr<Symbol> Owner;
    
    Symbol(const std::string& name, SymbolKind kind, Location loc)
        : Name(name), Kind(kind), Location(loc) {}
};

class TypeSymbol : public Symbol {
public:
    std::vector<std::string> TypeParams;
    std::vector<std::shared_ptr<Symbol>> Members;
    std::vector<std::string> Interfaces;
    std::optional<std::string> BaseType;
    bool IsInterface;
    bool IsStruct;
    bool IsEnum;
    
    TypeSymbol(const std::string& name, Location loc)
        : Symbol(name, SymbolKind::Type, loc), 
          IsInterface(false), IsStruct(false), IsEnum(false) {}
};

class FunctionSymbol : public Symbol {
public:
    std::vector<std::shared_ptr<Symbol>> Parameters;
    std::shared_ptr<Symbol> ReturnType;
    bool IsVirtual;
    bool IsOverride;
    bool IsStatic;
    bool IsAbstract;
    bool IsAsync;
    
    FunctionSymbol(const std::string& name, Location loc)
        : Symbol(name, SymbolKind::Function, loc),
          IsVirtual(false), IsOverride(false), 
          IsStatic(false), IsAbstract(false), IsAsync(false) {}
};

class VariableSymbol : public Symbol {
public:
    std::shared_ptr<Symbol> Type;
    bool IsMutable;
    bool IsParameter;
    bool IsLocal;
    
    VariableSymbol(const std::string& name, Location loc)
        : Symbol(name, SymbolKind::Variable, loc),
          IsMutable(false), IsParameter(false), IsLocal(false) {}
};

class Scope {
private:
    std::unordered_map<std::string, std::shared_ptr<Symbol>> Symbols;
    std::shared_ptr<Scope> Parent;
    
public:
    Scope() : Parent(nullptr) {}
    explicit Scope(std::shared_ptr<Scope> parent) : Parent(std::move(parent)) {}
    
    void define(std::shared_ptr<Symbol> symbol);
    std::shared_ptr<Symbol> lookup(const std::string& name) const;
    std::shared_ptr<Symbol> lookupLocal(const std::string& name) const;
    Scope* getParent() const { return Parent.get(); }
    
    std::vector<std::shared_ptr<Symbol>> getAllSymbols() const;
};

class SemanticAnalyzer {
private:
    const SourceManager& SM;
    std::shared_ptr<Scope> GlobalScope;
    std::shared_ptr<Scope> CurrentScope;
    std::vector<std::string> Errors;
    std::vector<std::string> Warnings;
    
    std::shared_ptr<Symbol> CurrentOwner;
    
    void enterScope();
    void exitScope();
    
    void defineSymbol(std::shared_ptr<Symbol> symbol);
    std::shared_ptr<Symbol> lookupSymbol(const std::string& name);
    
    void analyzeModule(ModuleDecl& module);
    void analyzeImport(ImportDecl& import);
    void analyzeClass(ClassDecl& classDecl);
    void analyzeInterface(InterfaceDecl& interfaceDecl);
    void analyzeFunction(FunctionDecl& func);
    void analyzeField(FieldDecl& field);
    
    void analyzeStatement(ASTNode& stmt);
    void analyzeExpression(ASTNode& expr);
    
    std::shared_ptr<Symbol> resolveType(TypeRefNode& typeRef);
    void validateAccess(AccessModifier access, const Location& loc);
    void validateOverride(FunctionSymbol& func, TypeSymbol& owner);
    void validateInheritance(TypeSymbol& classDecl);
    void validateContracts(ASTNode& node);
    
    void reportError(const std::string& msg, const Location& loc);
    void reportWarning(const std::string& msg, const Location& loc);
    
public:
    explicit SemanticAnalyzer(const SourceManager& sm);
    
    bool analyze(ModuleDecl& module);
    
    const std::vector<std::string>& getErrors() const { return Errors; }
    const std::vector<std::string>& getWarnings() const { return Warnings; }
    
    std::shared_ptr<Scope> getGlobalScope() const { return GlobalScope; }
};

} // namespace axiom

#endif // AXIOM_SEMANTIC_ANALYZER_H
