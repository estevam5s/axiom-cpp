#ifndef AXIOM_AST_H
#define AXIOM_AST_H

#include <memory>
#include <vector>
#include <string>
#include <optional>
#include <variant>
#include <unordered_map>
#include "lexer/Token.h"

namespace axiom {

enum class NodeKind {
    // Declarations
    Module,
    Import,
    Class,
    Interface,
    Impl,
    Function,
    Method,
    Field,
    Constructor,
    Parameter,
    Enum,
    EnumCase,
    Struct,
    Trait,
    
    // Statements
    Block,
    If,
    While,
    For,
    Match,
    MatchCase,
    Return,
    Yield,
    Break,
    Continue,
    Try,
    Catch,
    Throw,
    Assert,
    ExpressionStmt,
    Declaration,
    
    // Expressions
    Identifier,
    Literal,
    Binary,
    Unary,
    Call,
    Member,
    Index,
    New,
    Cast,
    Lambda,
    MatchExpr,
    Ternary,
    Assignment,
    CompoundAssignment,
    Await,
    Spawn,
    
    // Types
    TypeRef,
    ArrayType,
    SliceType,
    PointerType,
    ReferenceType,
    FunctionType,
    GenericType,
    OptionType,
    ResultType,
    
    // Annotations
    Annotation,
    ComplexityAnnotation,
    ContractAnnotation
};

class ASTNode {
public:
    Location Loc;
    NodeKind Kind;
    virtual ~ASTNode() = default;
    
protected:
    explicit ASTNode(NodeKind kind, Location loc) : Loc(loc), Kind(kind) {}
};

using ASTNodePtr = std::unique_ptr<ASTNode>;

// Forward declarations
class TypeNode;
class ExpressionNode;
class StatementNode;

// Declaration Nodes
class ModuleDecl : public ASTNode {
public:
    std::string Name;
    std::vector<ASTNodePtr> Declarations;
    
    ModuleDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Module, loc), Name(std::move(name)) {}
};

class ImportDecl : public ASTNode {
public:
    std::string Path;
    std::optional<std::string> Alias;
    std::vector<std::string> Components;
    
    ImportDecl(Location loc, std::string path)
        : ASTNode(NodeKind::Import, loc), Path(std::move(path)) {}
};

class ClassDecl : public ASTNode {
public:
    std::string Name;
    std::optional<std::string> BaseClass;
    std::vector<std::string> Interfaces;
    std::vector<ASTNodePtr> Members;
    AccessModifier Access;
    bool IsAbstract;
    bool IsFinal;
    
    ClassDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Class, loc), Name(std::move(name)), 
          Access(AccessModifier::Public), IsAbstract(false), IsFinal(false) {}
};

class InterfaceDecl : public ASTNode {
public:
    std::string Name;
    std::vector<std::string> ParentInterfaces;
    std::vector<ASTNodePtr> Methods;
    
    InterfaceDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Interface, loc), Name(std::move(name)) {}
};

class FunctionDecl : public ASTNode {
public:
    std::string Name;
    std::vector<ASTNodePtr> Parameters;
    ASTNodePtr ReturnType;
    ASTNodePtr Body;
    std::vector<ASTNodePtr> Annotations;
    bool IsStatic;
    bool IsVirtual;
    bool IsOverride;
    bool IsAsync;
    
    FunctionDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Function, loc), Name(std::move(name)),
          IsStatic(false), IsVirtual(false), IsOverride(false), IsAsync(false) {}
};

class FieldDecl : public ASTNode {
public:
    std::string Name;
    ASTNodePtr Type;
    ASTNodePtr InitialValue;
    AccessModifier Access;
    bool IsStatic;
    bool IsMutable;
    
    FieldDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Field, loc), Name(std::move(name)),
          Access(AccessModifier::Private), IsStatic(false), IsMutable(false) {}
};

class ParameterDecl : public ASTNode {
public:
    std::string Name;
    ASTNodePtr Type;
    ASTNodePtr DefaultValue;
    bool IsMut;
    bool IsRef;
    
    ParameterDecl(Location loc, std::string name)
        : ASTNode(NodeKind::Parameter, loc), Name(std::move(name)),
          IsMut(false), IsRef(false) {}
};

// Statement Nodes
class BlockStmt : public ASTNode {
public:
    std::vector<ASTNodePtr> Statements;
    
    explicit BlockStmt(Location loc) : ASTNode(NodeKind::Block, loc) {}
};

class IfStmt : public ASTNode {
public:
    ASTNodePtr Condition;
    ASTNodePtr ThenBranch;
    ASTNodePtr ElseBranch;
    
    IfStmt(Location loc) : ASTNode(NodeKind::If, loc) {}
};

class WhileStmt : public ASTNode {
public:
    ASTNodePtr Condition;
    ASTNodePtr Body;
    bool IsDoWhile;
    
    WhileStmt(Location loc) : ASTNode(NodeKind::While, loc), IsDoWhile(false) {}
};

class ForStmt : public ASTNode {
public:
    ASTNodePtr Init;
    ASTNodePtr Condition;
    ASTNodePtr Update;
    ASTNodePtr Body;
    std::string IteratorVar;
    
    ForStmt(Location loc) : ASTNode(NodeKind::For, loc) {}
};

class MatchStmt : public ASTNode {
public:
    ASTNodePtr Expr;
    std::vector<ASTNodePtr> Cases;
    
    MatchStmt(Location loc) : ASTNode(NodeKind::Match, loc) {}
};

class ReturnStmt : public ASTNode {
public:
    ASTNodePtr Value;
    
    ReturnStmt(Location loc) : ASTNode(NodeKind::Return, loc) {}
};

class ThrowStmt : public ASTNode {
public:
    ASTNodePtr Expr;
    
    ThrowStmt(Location loc) : ASTNode(NodeKind::Throw, loc) {}
};

class TryStmt : public ASTNode {
public:
    ASTNodePtr TryBlock;
    std::vector<ASTNodePtr> CatchBlocks;
    ASTNodePtr FinallyBlock;
    
    TryStmt(Location loc) : ASTNode(NodeKind::Try, loc) {}
};

// Expression Nodes
class IdentifierExpr : public ASTNode {
public:
    std::string Name;
    
    IdentifierExpr(Location loc, std::string name)
        : ASTNode(NodeKind::Identifier, loc), Name(std::move(name)) {}
};

class LiteralExpr : public ASTNode {
public:
    std::variant<std::monostate, std::string, int64_t, double, bool, char> Value;
    std::string Suffix;
    
    LiteralExpr(Location loc) : ASTNode(NodeKind::Literal, loc) {}
};

class BinaryExpr : public ASTNode {
public:
    TokenKind Op;
    ASTNodePtr Left;
    ASTNodePtr Right;
    
    BinaryExpr(Location loc, TokenKind op) 
        : ASTNode(NodeKind::Binary, loc), Op(op) {}
};

class UnaryExpr : public ASTNode {
public:
    TokenKind Op;
    ASTNodePtr Operand;
    
    UnaryExpr(Location loc, TokenKind op) 
        : ASTNode(NodeKind::Unary, loc), Op(op) {}
};

class CallExpr : public ASTNode {
public:
    ASTNodePtr Callee;
    std::vector<ASTNodePtr> Arguments;
    std::vector<std::pair<std::string, ASTNodePtr>> NamedArgs;
    
    CallExpr(Location loc) : ASTNode(NodeKind::Call, loc) {}
};

class MemberExpr : public ASTNode {
public:
    ASTNodePtr Object;
    std::string Member;
    bool IsArrow;
    
    MemberExpr(Location loc) : ASTNode(NodeKind::Member, loc), IsArrow(false) {}
};

class NewExpr : public ASTNode {
public:
    ASTNodePtr Type;
    std::vector<ASTNodePtr> Arguments;
    std::vector<std::pair<std::string, ASTNodePtr>> Initializers;
    
    NewExpr(Location loc) : ASTNode(NodeKind::New, loc) {}
};

class LambdaExpr : public ASTNode {
public:
    std::vector<ASTNodePtr> Parameters;
    ASTNodePtr ReturnType;
    ASTNodePtr Body;
    bool IsAsync;
    
    LambdaExpr(Location loc) : ASTNode(NodeKind::Lambda, loc), IsAsync(false) {}
};

class AssignmentExpr : public ASTNode {
public:
    ASTNodePtr Target;
    ASTNodePtr Value;
    
    AssignmentExpr(Location loc) : ASTNode(NodeKind::Assignment, loc) {}
};

// Type Nodes
class TypeRefNode : public ASTNode {
public:
    std::string Name;
    std::vector<ASTNodePtr> TypeArgs;
    bool IsNullable;
    bool IsReference;
    
    TypeRefNode(Location loc, std::string name)
        : ASTNode(NodeKind::TypeRef, loc), Name(std::move(name)),
          IsNullable(false), IsReference(false) {}
};

class ArrayTypeNode : public ASTNode {
public:
    ASTNodePtr ElementType;
    std::optional<ASTNodePtr> Size;
    
    ArrayTypeNode(Location loc) : ASTNode(NodeKind::ArrayType, loc) {}
};

class FunctionTypeNode : public ASTNode {
public:
    std::vector<ASTNodePtr> ParamTypes;
    ASTNodePtr ReturnType;
    
    FunctionTypeNode(Location loc) : ASTNode(NodeKind::FunctionType, loc) {}
};

// Annotation Nodes
class AnnotationNode : public ASTNode {
public:
    std::string Name;
    std::vector<ASTNodePtr> Arguments;
    
    AnnotationNode(Location loc, std::string name)
        : ASTNode(NodeKind::Annotation, loc), Name(std::move(name)) {}
};

class ComplexityAnnotation : public ASTNode {
public:
    std::string Complexity;
    std::string TimeSpace;
    
    ComplexityAnnotation(Location loc, std::string complexity)
        : ASTNode(NodeKind::ComplexityAnnotation, loc), 
          Complexity(std::move(complexity)), TimeSpace("time") {}
};

class ContractNode : public ASTNode {
public:
    std::string Kind;  // requires, ensures, invariant
    ASTNodePtr Condition;
    std::string Message;
    
    ContractNode(Location loc, std::string kind)
        : ASTNode(NodeKind::ContractAnnotation, loc), Kind(std::move(kind)) {}
};

// AST Builder
class ASTBuilder {
public:
    std::unique_ptr<ModuleDecl> Module;
    
    ASTBuilder();
    void setModuleName(const std::string& name);
    void addDeclaration(ASTNodePtr decl);
    
    template<typename T, typename... Args>
    std::unique_ptr<T> make(Args&&... args);
};

} // namespace axiom

#endif // AXIOM_AST_H
