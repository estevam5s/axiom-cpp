#ifndef AXIOM_LEXER_H
#define AXIOM_LEXER_H

#include "Token.h"
#include <vector>
#include <functional>
#include <memory>

namespace axiom {

class Lexer {
private:
    SourceManager& SM;
    size_t CurrentPos;
    Location CurrentLoc;
    std::vector<Token> Tokens;
    
    char currentChar() const;
    char peekChar(size_t offset = 1) const;
    void advance();
    void advanceLine();
    
    Location getCurrentLocation() const;
    
    Token scanToken();
    Token scanIdentifier();
    Token scanNumber();
    Token scanString();
    Token scanChar();
    Token scanComment();
    Token scanOperator();
    
    bool isIdentifierStart(char c) const;
    bool isIdentifierChar(char c) const;
    bool isDigit(char c) const;
    bool isHexDigit(char c) const;
    bool isOctalDigit(char c) const;
    
    Token makeToken(TokenKind kind);
    Token makeToken(TokenKind kind, const std::variant<std::monostate, std::string, int64_t, double, bool, char>& value);
    
public:
    explicit Lexer(SourceManager& sm);
    
    std::vector<Token> tokenize();
    const std::vector<Token>& getTokens() const { return Tokens; }
    
    static std::string_view getKeyword(const std::string& name);
    static bool isKeyword(const std::string& name);
};

} // namespace axiom

#endif // AXIOM_LEXER_H
