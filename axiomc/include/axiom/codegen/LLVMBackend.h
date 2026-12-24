#ifndef AXIOM_LLVM_BACKEND_H
#define AXIOM_LLVM_BACKEND_H

#include "parser/AST.h"
#include "lexer/Token.h"
#include <string>
#include <memory>
#include <vector>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Module.h>
#include <llvm/Target/TargetMachine.h>

namespace axiom {

class TypeInfo {
public:
    llvm::Type* LLVMTy;
    std::string Name;
    bool IsPointer;
    bool IsReference;
    
    TypeInfo(llvm::Type* ty, const std::string& name)
        : LLVMTy(ty), Name(name), IsPointer(false), IsReference(false) {}
};

class LLVMBackend {
private:
    const SourceManager& SM;
    std::unique_ptr<llvm::LLVMContext> Context;
    std::unique_ptr<llvm::Module> Module;
    std::unique_ptr<llvm::IRBuilder<>> Builder;
    std::unique_ptr<llvm::TargetMachine> TargetMachine;
    
    std::unordered_map<std::string, llvm::Value*> NamedValues;
    std::unordered_map<std::string, std::shared_ptr<TypeInfo>> Types;
    
    std::string TargetTriple;
    int OptimizationLevel;
    
    void initializeTypes();
    std::shared_ptr<TypeInfo> getOrCreateType(const std::string& name);
    
    llvm::Value* generate(ModuleDecl& module);
    llvm::Value* generate(ClassDecl& classDecl);
    llvm::Value* generate(FunctionDecl& func);
    llvm::Value* generate(FieldDecl& field);
    llvm::Value* generate(StatementNode& stmt);
    llvm::Value* generate(ExpressionNode& expr);
    
    llvm::Value* generateBinaryOp(TokenKind op, llvm::Value* left, llvm::Value* right);
    llvm::Value* generateUnaryOp(TokenKind op, llvm::Value* operand);
    
    llvm::Function* generateFunctionPrototype(FunctionDecl& func);
    llvm::Value* generateCall(CallExpr& call);
    llvm::Value* generateMemberAccess(MemberExpr& member);
    llvm::Value* generateNew(NewExpr& newExpr);
    
    void optimizeModule();
    bool emitBinary(const std::string& outputPath);
    bool emitLLVM(const std::string& outputPath);
    bool emitCPP(const std::string& outputPath);
    
public:
    explicit LLVMBackend(const SourceManager& sm);
    
    bool generate(ModuleDecl& module);
    void setTarget(const std::string& triple) { TargetTriple = triple; }
    void setOptimizationLevel(int level) { OptimizationLevel = level; }
    
    bool emitBinary(const std::string& outputPath);
};

} // namespace axiom

#endif // AXIOM_LLVM_BACKEND_H
