#ifndef AXIOM_PARSER_H
#define AXIOM_PARSER_H

#include "lexer/Lexer.h"
#include "parser/AST.h"
#include <memory>
#include <vector>
#include <optional>

namespace axiom {

class Parser {
private:
    const std::vector<Token>& Tokens;
    size_t CurrentIndex;
    ASTBuilder Builder;
    
    const Token& currentToken() const;
    const Token& peekToken(size_t offset = 1) const;
    bool check(TokenKind kind) const;
    bool checkAhead(TokenKind kind) const;
    bool match(TokenKind kind);
    bool matchAhead(TokenKind kind);
    const Token& consume();
    const Token& consume(TokenKind kind);
    
    Location getCurrentLocation() const;
    
    // Error recovery
    void synchronize();
    void reportError(const std::string& message);
    
    // Parsing functions
    ASTNodePtr parseModule();
    ASTNodePtr parseImport();
    ASTNodePtr parseTopLevelDeclaration();
    
    ASTNodePtr parseClassDeclaration();
    ASTNodePtr parseInterfaceDeclaration();
    ASTNodePtr parseImplDeclaration();
    ASTNodePtr parseFunctionDeclaration();
    ASTNodePtr parseFieldDeclaration();
    
    ASTNodePtr parseStatement();
    ASTNodePtr parseBlock();
    ASTNodePtr parseIfStatement();
    ASTNodePtr parseWhileStatement();
    ASTNodePtr parseForStatement();
    ASTNodePtr parseMatchStatement();
    ASTNodePtr parseReturnStatement();
    ASTNodePtr parseTryStatement();
    
    ASTNodePtr parseExpression();
    ASTNodePtr parseAssignment();
    ASTNodePtr parseTernary();
    ASTNodePtr parseLogicalOr();
    ASTNodePtr parseLogicalAnd();
    ASTNodePtr parseBitwiseOr();
    ASTNodePtr parseBitwiseXor();
    ASTNodePtr parseBitwiseAnd();
    ASTNodePtr parseEquality();
    ASTNodePtr parseComparison();
    ASTNodePtr parseShift();
    ASTNodePtr parseTerm();
    ASTNodePtr parseFactor();
    ASTNodePtr parseUnary();
    ASTNodePtr parsePostfix();
    ASTNodePtr parsePrimary();
    
    ASTNodePtr parseType();
    ASTNodePtr parseTypeRef();
    ASTNodePtr parseFunctionType();
    
    ASTNodePtr parseParameter();
    ASTNodePtr parseAnnotation();
    ASTNodePtr parseContract();
    
    std::vector<ASTNodePtr> parseCommaSeparated(ASTNodePtr (*parser)());
    std::vector<ASTNodePtr> parseDelimited(TokenKind open, TokenKind close, ASTNodePtr (*parser)());
    
public:
    explicit Parser(const std::vector<Token>& tokens);
    
    std::unique_ptr<ModuleDecl> parse();
    
    bool hasErrors() const { return Errors.size() > 0; }
    const std::vector<std::string>& getErrors() const { return Errors; }
    
private:
    std::vector<std::string> Errors;
};

} // namespace axiom

#endif // AXIOM_PARSER_H
