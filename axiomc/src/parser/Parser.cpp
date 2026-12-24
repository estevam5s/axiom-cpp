#include "parser/Parser.h"
#include <iostream>

namespace axiom {

Parser::Parser(const std::vector<Token>& tokens) 
    : Tokens(tokens), CurrentIndex(0) {}

const Token& Parser::currentToken() const {
    if (CurrentIndex >= Tokens.size()) {
        return Tokens.back();
    }
    return Tokens[CurrentIndex];
}

const Token& Parser::peekToken(size_t offset) const {
    size_t idx = CurrentIndex + offset;
    if (idx >= Tokens.size()) {
        return Tokens.back();
    }
    return Tokens[idx];
}

bool Parser::check(TokenKind kind) const {
    return currentToken().Kind == kind;
}

bool Parser::checkAhead(TokenKind kind) const {
    return peekToken().Kind == kind;
}

bool Parser::match(TokenKind kind) {
    if (check(kind)) {
        CurrentIndex++;
        return true;
    }
    return false;
}

bool Parser::matchAhead(TokenKind kind) {
    if (checkAhead(kind)) {
        CurrentIndex++;
        return true;
    }
    return false;
}

const Token& Parser::consume() {
    if (CurrentIndex < Tokens.size()) {
        return Tokens[CurrentIndex++];
    }
    return Tokens.back();
}

const Token& Parser::consume(TokenKind kind) {
    if (check(kind)) {
        return consume();
    }
    reportError("Expected " + std::to_string(static_cast<int>(kind)));
    return Tokens.back();
}

Location Parser::getCurrentLocation() const {
    return currentToken().Start;
}

void Parser::reportError(const std::string& message) {
    Errors.push_back(currentToken().Start.toString() + ": " + message);
}

void Parser::synchronize() {
    while (!check(TokenKind::Eof)) {
        if (check(TokenKind::Semicolon)) {
            consume();
            return;
        }
        consume();
    }
}

std::unique_ptr<ModuleDecl> Parser::parse() {
    auto module = std::make_unique<ModuleDecl>(Location(), "main");
    
    while (!check(TokenKind::Eof)) {
        if (match(TokenKind::Eof)) break;
        
        auto decl = parseTopLevelDeclaration();
        if (decl) {
            module->Declarations.push_back(std::move(decl));
        }
    }
    
    return module;
}

ASTNodePtr Parser::parseTopLevelDeclaration() {
    if (match(TokenKind::Kw_module)) {
        return parseModule();
    }
    if (match(TokenKind::Kw_import)) {
        return parseImport();
    }
    if (match(TokenKind::Kw_class)) {
        return parseClassDeclaration();
    }
    if (match(TokenKind::Kw_interface)) {
        return parseInterfaceDeclaration();
    }
    if (match(TokenKind::Kw_impl)) {
        return parseImplDeclaration();
    }
    if (match(TokenKind::Kw_fn) || match(TokenKind::Kw_func)) {
        return parseFunctionDeclaration();
    }
    
    return parseStatement();
}

ASTNodePtr Parser::parseModule() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    consume(TokenKind::Semicolon);
    
    return std::make_unique<ModuleDecl>(loc, name);
}

ASTNodePtr Parser::parseImport() {
    Location loc = getCurrentLocation();
    std::string path = std::get<std::string>(currentToken().Value);
    consume();
    
    std::optional<std::string> alias;
    if (match(TokenKind::Kw_as)) {
        alias = std::get<std::string>(currentToken().Value);
        consume();
    }
    
    consume(TokenKind::Semicolon);
    
    auto import = std::make_unique<ImportDecl>(loc, path);
    import->Alias = alias;
    return import;
}

ASTNodePtr Parser::parseClassDeclaration() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    auto classDecl = std::make_unique<ClassDecl>(loc, name);
    
    if (match(TokenKind::Kw_extends)) {
        classDecl->BaseClass = std::get<std::string>(currentToken().Value);
        consume();
    }
    
    if (match(TokenKind::Kw_implements)) {
        while (!check(TokenKind::L_brace)) {
            classDecl->Interfaces.push_back(std::get<std::string>(currentToken().Value));
            consume();
            if (check(TokenKind::Op_comma)) {
                consume();
            }
        }
    }
    
    if (match(TokenKind::L_brace)) {
        while (!check(TokenKind::R_brace)) {
            auto member = parseFieldDeclaration();
            if (member) {
                classDecl->Members.push_back(std::move(member));
            }
        }
        consume(TokenKind::R_brace);
    }
    
    return classDecl;
}

ASTNodePtr Parser::parseInterfaceDeclaration() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    return std::make_unique<InterfaceDecl>(loc, name);
}

ASTNodePtr Parser::parseImplDeclaration() {
    Location loc = getCurrentLocation();
    consume();
    return nullptr;
}

ASTNodePtr Parser::parseFunctionDeclaration() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    auto func = std::make_unique<FunctionDecl>(loc, name);
    
    if (match(TokenKind::L_paren)) {
        if (!check(TokenKind::R_paren)) {
            do {
                func->Parameters.push_back(parseParameter());
            } while (match(TokenKind::Op_comma));
        }
        consume(TokenKind::R_paren);
    }
    
    if (match(TokenKind::Op_arrow)) {
        func->ReturnType = parseType();
    }
    
    if (check(TokenKind::L_brace)) {
        func->Body = parseBlock();
    }
    
    return func;
}

ASTNodePtr Parser::parseFieldDeclaration() {
    Location loc = getCurrentLocation();
    
    auto field = std::make_unique<FieldDecl>(loc, std::get<std::string>(currentToken().Value));
    consume();
    
    if (match(TokenKind::Op_colon)) {
        field->Type = parseType();
    }
    
    if (match(TokenKind::Op_eq)) {
        field->InitialValue = parseExpression();
    }
    
    consume(TokenKind::Semicolon);
    return field;
}

ASTNodePtr Parser::parseParameter() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    auto param = std::make_unique<ParameterDecl>(loc, name);
    
    if (match(TokenKind::Op_colon)) {
        param->Type = parseType();
    }
    
    if (match(TokenKind::Kw_mut)) {
        param->IsMut = true;
    }
    
    return param;
}

ASTNodePtr Parser::parseStatement() {
    if (check(TokenKind::L_brace)) {
        return parseBlock();
    }
    if (match(TokenKind::Kw_if)) {
        return parseIfStatement();
    }
    if (match(TokenKind::Kw_while)) {
        return parseWhileStatement();
    }
    if (match(TokenKind::Kw_for)) {
        return parseForStatement();
    }
    if (match(TokenKind::Kw_return)) {
        return parseReturnStatement();
    }
    
    auto expr = parseExpression();
    consume(TokenKind::Semicolon);
    return expr;
}

ASTNodePtr Parser::parseBlock() {
    Location loc = getCurrentLocation();
    consume(TokenKind::L_brace);
    
    auto block = std::make_unique<BlockStmt>(loc);
    
    while (!check(TokenKind::R_brace) && !check(TokenKind::Eof)) {
        block->Statements.push_back(parseStatement());
    }
    
    consume(TokenKind::R_brace);
    return block;
}

ASTNodePtr Parser::parseIfStatement() {
    Location loc = getCurrentLocation();
    auto ifStmt = std::make_unique<IfStmt>(loc);
    
    consume(TokenKind::L_paren);
    ifStmt->Condition = parseExpression();
    consume(TokenKind::R_paren);
    
    ifStmt->ThenBranch = parseStatement();
    
    if (match(TokenKind::Kw_else)) {
        ifStmt->ElseBranch = parseStatement();
    }
    
    return ifStmt;
}

ASTNodePtr Parser::parseWhileStatement() {
    Location loc = getCurrentLocation();
    auto whileStmt = std::make_unique<WhileStmt>(loc);
    
    consume(TokenKind::L_paren);
    whileStmt->Condition = parseExpression();
    consume(TokenKind::R_paren);
    
    whileStmt->Body = parseStatement();
    return whileStmt;
}

ASTNodePtr Parser::parseForStatement() {
    Location loc = getCurrentLocation();
    consume(TokenKind::L_paren);
    
    if (!check(TokenKind::Semicolon)) {
        auto forStmt = std::make_unique<ForStmt>(loc);
        forStmt->Init = parseExpression();
        consume(TokenKind::Semicolon);
        forStmt->Condition = parseExpression();
        consume(TokenKind::Semicolon);
        forStmt->Update = parseExpression();
        consume(TokenKind::R_paren);
        forStmt->Body = parseStatement();
        return forStmt;
    }
    
    consume(TokenKind::Semicolon);
    consume(TokenKind::Semicolon);
    consume(TokenKind::R_paren);
    
    return parseStatement();
}

ASTNodePtr Parser::parseReturnStatement() {
    Location loc = getCurrentLocation();
    auto ret = std::make_unique<ReturnStmt>(loc);
    
    if (!check(TokenKind::Semicolon)) {
        ret->Value = parseExpression();
    }
    
    consume(TokenKind::Semicolon);
    return ret;
}

ASTNodePtr Parser::parseTryStatement() {
    Location loc = getCurrentLocation();
    auto tryStmt = std::make_unique<TryStmt>(loc);
    
    tryStmt->TryBlock = parseBlock();
    
    while (match(TokenKind::Kw_catch)) {
        tryStmt->CatchBlocks.push_back(parseBlock());
    }
    
    if (match(TokenKind::Kw_finally)) {
        tryStmt->FinallyBlock = parseBlock();
    }
    
    return tryStmt;
}

ASTNodePtr Parser::parseExpression() {
    return parseAssignment();
}

ASTNodePtr Parser::parseAssignment() {
    auto left = parseTernary();
    
    if (check(TokenKind::Op_eq) || 
        check(TokenKind::Op_plus_eq) ||
        check(TokenKind::Op_minus_eq)) {
        TokenKind op = currentToken().Kind;
        consume();
        
        auto assign = std::make_unique<AssignmentExpr>(left->Loc);
        assign->Target = std::move(left);
        assign->Value = parseExpression();
        return assign;
    }
    
    return left;
}

ASTNodePtr Parser::parseTernary() {
    auto condition = parseLogicalOr();
    
    if (match(TokenKind::Op_quest)) {
        auto thenBranch = parseExpression();
        consume(TokenKind::Op_colon);
        auto elseBranch = parseTernary();
        
        auto ternary = std::make_unique<BinaryExpr>(condition->Loc, TokenKind::Op_quest);
        return ternary;
    }
    
    return condition;
}

ASTNodePtr Parser::parseLogicalOr() {
    auto left = parseLogicalAnd();
    
    while (match(TokenKind::Kw_or)) {
        auto right = parseLogicalAnd();
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, TokenKind::Kw_or);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseLogicalAnd() {
    auto left = parseBitwiseOr();
    
    while (match(TokenKind::Kw_and)) {
        auto right = parseBitwiseOr();
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, TokenKind::Kw_and);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseBitwiseOr() { return parseBitwiseXor(); }
ASTNodePtr Parser::parseBitwiseXor() { return parseBitwiseAnd(); }
ASTNodePtr Parser::parseBitwiseAnd() { return parseEquality(); }

ASTNodePtr Parser::parseEquality() {
    auto left = parseComparison();
    
    while (check(TokenKind::Op_eq_eq) || check(TokenKind::Op_bang_eq)) {
        TokenKind op = currentToken().Kind;
        consume();
        auto right = parseComparison();
        
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, op);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseComparison() {
    auto left = parseTerm();
    
    while (check(TokenKind::Op_lt) || check(TokenKind::Op_gt) ||
           check(TokenKind::Op_le) || check(TokenKind::Op_ge)) {
        TokenKind op = currentToken().Kind;
        consume();
        auto right = parseTerm();
        
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, op);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseTerm() {
    auto left = parseFactor();
    
    while (check(TokenKind::Op_plus) || check(TokenKind::Op_minus)) {
        TokenKind op = currentToken().Kind;
        consume();
        auto right = parseFactor();
        
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, op);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseFactor() {
    auto left = parseUnary();
    
    while (check(TokenKind::Op_star) || check(TokenKind::Op_slash) || 
           check(TokenKind::Op_percent)) {
        TokenKind op = currentToken().Kind;
        consume();
        auto right = parseUnary();
        
        auto binOp = std::make_unique<BinaryExpr>(left->Loc, op);
        binOp->Left = std::move(left);
        binOp->Right = std::move(right);
        left = std::move(binOp);
    }
    
    return left;
}

ASTNodePtr Parser::parseUnary() {
    if (check(TokenKind::Op_bang) || check(TokenKind::Op_minus) ||
        check(TokenKind::Op_amp) || check(TokenKind::Op_star)) {
        TokenKind op = currentToken().Kind;
        consume();
        auto operand = parseUnary();
        
        auto unary = std::make_unique<UnaryExpr>(operand->Loc, op);
        unary->Operand = std::move(operand);
        return unary;
    }
    
    return parsePostfix();
}

ASTNodePtr Parser::parsePostfix() {
    auto expr = parsePrimary();
    
    while (true) {
        if (match(TokenKind::Op_dot)) {
            auto member = std::make_unique<MemberExpr>(expr->Loc);
            member->Object = std::move(expr);
            member->Member = std::get<std::string>(currentToken().Value);
            consume();
            expr = std::move(member);
        } else if (match(TokenKind::L_paren)) {
            auto call = std::make_unique<CallExpr>(expr->Loc);
            call->Callee = std::move(expr);
            
            if (!check(TokenKind::R_paren)) {
                do {
                    call->Arguments.push_back(parseExpression());
                } while (match(TokenKind::Op_comma));
            }
            
            consume(TokenKind::R_paren);
            expr = std::move(call);
        } else if (match(TokenKind::L_bracket)) {
            auto index = std::make_unique<IndexExpr>(expr->Loc);
            index->Object = std::move(expr);
            index->Index = parseExpression();
            consume(TokenKind::R_bracket);
            expr = std::move(index);
        } else {
            break;
        }
    }
    
    return expr;
}

ASTNodePtr Parser::parsePrimary() {
    if (check(TokenKind::Identifier)) {
        auto ident = std::make_unique<IdentifierExpr>(
            currentToken().Start,
            std::get<std::string>(currentToken().Value)
        );
        consume();
        return ident;
    }
    
    if (check(TokenKind::IntegerLiteral) || check(TokenKind::FloatLiteral) ||
        check(TokenKind::StringLiteral) || check(TokenKind::CharLiteral)) {
        auto lit = std::make_unique<LiteralExpr>(currentToken().Start);
        lit->Value = currentToken().Value;
        consume();
        return lit;
    }
    
    if (check(TokenKind::Kw_true) || check(TokenKind::Kw_false)) {
        auto lit = std::make_unique<LiteralExpr>(currentToken().Start);
        lit->Value = (currentToken().Kind == TokenKind::Kw_true);
        consume();
        return lit;
    }
    
    if (match(TokenKind::L_paren)) {
        auto expr = parseExpression();
        consume(TokenKind::R_paren);
        return expr;
    }
    
    if (match(TokenKind::Kw_new)) {
        auto newExpr = std::make_unique<NewExpr>(getCurrentLocation());
        newExpr->Type = parseType();
        
        if (match(TokenKind::L_paren)) {
            if (!check(TokenKind::R_paren)) {
                do {
                    newExpr->Arguments.push_back(parseExpression());
                } while (match(TokenKind::Op_comma));
            }
            consume(TokenKind::R_paren);
        }
        
        return newExpr;
    }
    
    return nullptr;
}

ASTNodePtr Parser::parseType() {
    return parseTypeRef();
}

ASTNodePtr Parser::parseTypeRef() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    auto typeRef = std::make_unique<TypeRefNode>(loc, name);
    
    if (match(TokenKind::Op_lt)) {
        while (!check(TokenKind::Op_gt)) {
            typeRef->TypeArgs.push_back(parseType());
            if (check(TokenKind::Op_comma)) {
                consume();
            }
        }
        consume(TokenKind::Op_gt);
    }
    
    if (match(TokenKind::Op_quest)) {
        typeRef->IsNullable = true;
    }
    
    return typeRef;
}

ASTNodePtr Parser::parseFunctionType() {
    return parseTypeRef();
}

ASTNodePtr Parser::parseAnnotation() {
    Location loc = getCurrentLocation();
    std::string name = std::get<std::string>(currentToken().Value);
    consume();
    
    auto annotation = std::make_unique<AnnotationNode>(loc, name);
    
    if (match(TokenKind::L_paren)) {
        if (!check(TokenKind::R_paren)) {
            do {
                annotation->Arguments.push_back(parseExpression());
            } while (match(TokenKind::Op_comma));
        }
        consume(TokenKind::R_paren);
    }
    
    return annotation;
}

ASTNodePtr Parser::parseContract() {
    return nullptr;
}

std::vector<ASTNodePtr> Parser::parseCommaSeparated(ASTNodePtr (*parser)()) {
    std::vector<ASTNodePtr> results;
    
    if (!parser) return results;
    
    do {
        results.push_back(parser());
    } while (match(TokenKind::Op_comma));
    
    return results;
}

std::vector<ASTNodePtr> Parser::parseDelimited(TokenKind open, TokenKind close, ASTNodePtr (*parser)()) {
    std::vector<ASTNodePtr> results;
    
    if (!match(open)) return results;
    
    if (!check(close)) {
        do {
            results.push_back(parser());
        } while (match(TokenKind::Op_comma));
    }
    
    consume(close);
    return results;
}

} // namespace axiom
