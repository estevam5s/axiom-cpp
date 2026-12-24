#include "axiom/lexer/Lexer.h"
#include "axiom/lexer/Keywords.h"
#include <cctype>
#include <unordered_map>

namespace axiom {

Lexer::Lexer(SourceManager& sm) : SM(sm), CurrentPos(0), CurrentLoc() {
    CurrentLoc.Filename = sm.getFilename();
}

char Lexer::currentChar() const {
    if (CurrentPos >= SM.getLength()) {
        return '\0';
    }
    return SM.getChar(CurrentPos);
}

char Lexer::peekChar(size_t offset) const {
    size_t pos = CurrentPos + offset;
    if (pos >= SM.getLength()) {
        return '\0';
    }
    return SM.getChar(pos);
}

void Lexer::advance() {
    if (currentChar() == '\n') {
        advanceLine();
    } else {
        CurrentLoc.Column++;
    }
    CurrentPos++;
}

void Lexer::advanceLine() {
    CurrentLoc.Line++;
    CurrentLoc.Column = 1;
}

Location Lexer::getCurrentLocation() const {
    return CurrentLoc;
}

bool Lexer::isIdentifierStart(char c) const {
    return std::isalpha(c) || c == '_' || c == '$';
}

bool Lexer::isIdentifierChar(char c) const {
    return std::isalnum(c) || c == '_' || c == '$';
}

bool Lexer::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Lexer::isHexDigit(char c) const {
    return isDigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

bool Lexer::isOctalDigit(char c) const {
    return c >= '0' && c <= '7';
}

std::vector<Token> Lexer::tokenize() {
    while (!SM.isEof(CurrentPos)) {
        Location start = getCurrentLocation();
        Token token = scanToken();
        
        if (token.Kind != TokenKind::Whitespace && 
            token.Kind != TokenKind::Comment) {
            token.Start = start;
            Tokens.push_back(token);
        }
    }
    
    Location end = getCurrentLocation();
    Tokens.push_back(Token(TokenKind::Eof, end, end));
    
    return Tokens;
}

Token Lexer::scanToken() {
    if (isIdentifierStart(currentChar())) {
        return scanIdentifier();
    }
    
    if (isDigit(currentChar())) {
        return scanNumber();
    }
    
    switch (currentChar()) {
        case '"':
        case '\'':
            if (currentChar() == '"') {
                return scanString();
            }
            return scanChar();
            
        case '/':
            if (peekChar() == '/') {
                return scanComment();
            }
            break;
            
        case ' ':
        case '\t':
        case '\n':
        case '\r':
            return scanWhitespace();
            
        case '(': return makeToken(TokenKind::L_paren);
        case ')': return makeToken(TokenKind::R_paren);
        case '{': return makeToken(TokenKind::L_brace);
        case '}': return makeToken(TokenKind::R_brace);
        case '[': return makeToken(TokenKind::L_bracket);
        case ']': return makeToken(TokenKind::R_bracket);
        case ',': return makeToken(TokenKind::Op_comma);
        case ';': return makeToken(TokenKind::Op_semicolon);
        case ':': return makeToken(TokenKind::Op_colon);
        case '?': return makeToken(TokenKind::Op_quest);
        case '~': return makeToken(TokenKind::Op_tilde);
        case '^': return makeToken(TokenKind::Op_caret);
    }
    
    return scanOperator();
}

Token Lexer::scanIdentifier() {
    Location start = getCurrentLocation();
    std::string text;
    
    while (isIdentifierChar(currentChar()) && !SM.isEof(CurrentPos)) {
        text += currentChar();
        advance();
    }
    
    Token token;
    token.Kind = TokenKind::Identifier;
    token.Start = start;
    token.End = getCurrentLocation();
    
    if (isKeyword(text)) {
        token.Kind = static_cast<TokenKind>(getKeywordTokenKind(text).value());
    }
    
    return token;
}

Token Lexer::scanNumber() {
    Location start = getCurrentLocation();
    std::string text;
    bool isFloat = false;
    
    while (isDigit(currentChar()) || currentChar() == '_') {
        if (currentChar() != '_') {
            text += currentChar();
        }
        advance();
    }
    
    if (currentChar() == '.' && isDigit(peekChar())) {
        isFloat = true;
        text += '.';
        advance();
        
        while (isDigit(currentChar()) || currentChar() == '_') {
            if (currentChar() != '_') {
                text += currentChar();
            }
            advance();
        }
    }
    
    if (currentChar() == 'e' || currentChar() == 'E') {
        isFloat = true;
        text += currentChar();
        advance();
        
        if (currentChar() == '+' || currentChar() == '-') {
            text += currentChar();
            advance();
        }
        
        while (isDigit(currentChar())) {
            text += currentChar();
            advance();
        }
    }
    
    if (currentChar() == 'f' || currentChar() == 'F') {
        isFloat = true;
        advance();
    } else if (currentChar() == 'i' || currentChar() == 'u' || currentChar() == 'l') {
        while (isIdentifierChar(currentChar())) {
            text += currentChar();
            advance();
        }
    }
    
    Token token;
    token.Start = start;
    token.End = getCurrentLocation();
    
    if (isFloat) {
        token.Kind = TokenKind::FloatLiteral;
        token.Value = std::stod(text);
    } else {
        token.Kind = TokenKind::IntegerLiteral;
        token.Value = std::stoll(text);
    }
    
    return token;
}

Token Lexer::scanString() {
    Location start = getCurrentLocation();
    advance();
    
    std::string text;
    while (currentChar() != '"' && !SM.isEof(CurrentPos)) {
        if (currentChar() == '\\') {
            advance();
            switch (currentChar()) {
                case 'n': text += '\n'; break;
                case 't': text += '\t'; break;
                case 'r': text += '\r'; break;
                case '\\': text += '\\'; break;
                case '"': text += '"'; break;
                case '\'': text += '\''; break;
                default: text += currentChar(); break;
            }
        } else {
            text += currentChar();
        }
        advance();
    }
    
    if (SM.isEof(CurrentPos)) {
        // Error: unterminated string
    }
    
    advance();
    
    Token token;
    token.Kind = TokenKind::StringLiteral;
    token.Start = start;
    token.End = getCurrentLocation();
    token.Value = text;
    
    return token;
}

Token Lexer::scanChar() {
    Location start = getCurrentLocation();
    advance();
    
    char ch = currentChar();
    if (currentChar() == '\\') {
        advance();
        switch (currentChar()) {
            case 'n': ch = '\n'; break;
            case 't': ch = '\t'; break;
            case 'r': ch = '\r'; break;
            case '\\': ch = '\\'; break;
            case '\'': ch = '\''; break;
            default: ch = currentChar(); break;
        }
    }
    
    advance();
    
    if (currentChar() != '\'') {
        // Error: expected closing quote
    }
    advance();
    
    Token token;
    token.Kind = TokenKind::CharLiteral;
    token.Start = start;
    token.End = getCurrentLocation();
    token.Value = ch;
    
    return token;
}

Token Lexer::scanComment() {
    Location start = getCurrentLocation();
    std::string text;
    
    advance();
    advance();
    
    while (currentChar() != '\n' && !SM.isEof(CurrentPos)) {
        text += currentChar();
        advance();
    }
    
    Token token;
    token.Kind = TokenKind::Comment;
    token.Start = start;
    token.End = getCurrentLocation();
    token.Value = text;
    
    return token;
}

Token Lexer::scanWhitespace() {
    Location start = getCurrentLocation();
    
    while (!SM.isEof(CurrentPos) && std::isspace(currentChar())) {
        advance();
    }
    
    Token token;
    token.Kind = TokenKind::Whitespace;
    token.Start = start;
    token.End = getCurrentLocation();
    
    return token;
}

Token Lexer::scanOperator() {
    Location start = getCurrentLocation();
    char c = currentChar();
    
    advance();
    
    Token token;
    token.Start = start;
    token.End = getCurrentLocation();
    
    switch (c) {
        case '+':
            if (currentChar() == '+') { advance(); token.Kind = TokenKind::Op_plus_plus; }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_plus_eq; }
            else token.Kind = TokenKind::Op_plus;
            break;
        case '-':
            if (currentChar() == '-') { advance(); token.Kind = TokenKind::Op_minus_minus; }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_minus_eq; }
            else if (currentChar() == '>') { advance(); token.Kind = TokenKind::Op_arrow; }
            else token.Kind = TokenKind::Op_minus;
            break;
        case '*':
            if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_star_eq; }
            else token.Kind = TokenKind::Op_star;
            break;
        case '/':
            if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_slash_eq; }
            else token.Kind = TokenKind::Op_slash;
            break;
        case '%':
            if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_percent_eq; }
            else token.Kind = TokenKind::Op_percent;
            break;
        case '&':
            if (currentChar() == '&') { advance(); token.Kind = TokenKind::Kw_and; }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_amp_eq; }
            else token.Kind = TokenKind::Op_amp;
            break;
        case '|':
            if (currentChar() == '|') { advance(); token.Kind = TokenKind::Kw_or; }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_pipe_eq; }
            else token.Kind = TokenKind::Op_pipe;
            break;
        case '=':
            if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_eq_eq; }
            else token.Kind = TokenKind::Op_eq;
            break;
        case '!':
            if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_bang_eq; }
            else token.Kind = TokenKind::Op_bang;
            break;
        case '<':
            if (currentChar() == '<') { 
                advance(); 
                if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_lsh_eq; }
                else token.Kind = TokenKind::Op_lsh;
            }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_le; }
            else token.Kind = TokenKind::Op_lt;
            break;
        case '>':
            if (currentChar() == '>') { 
                advance(); 
                if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_rsh_eq; }
                else token.Kind = TokenKind::Op_rsh;
            }
            else if (currentChar() == '=') { advance(); token.Kind = TokenKind::Op_ge; }
            else token.Kind = TokenKind::Op_gt;
            break;
        case '.':
            token.Kind = TokenKind::Op_dot;
            break;
        case ':':
            token.Kind = TokenKind::Op_colon;
            break;
        default:
            token.Kind = TokenKind::Unknown;
            break;
    }
    
    return token;
}

Token Lexer::makeToken(TokenKind kind) {
    Token token;
    token.Kind = kind;
    token.Start = getCurrentLocation();
    token.End = getCurrentLocation();
    return token;
}

Token Lexer::makeToken(TokenKind kind, const std::variant<std::monostate, std::string, int64_t, double, bool, char>& value) {
    Token token;
    token.Kind = kind;
    token.Start = getCurrentLocation();
    token.End = getCurrentLocation();
    token.Value = value;
    return token;
}

bool Lexer::isKeyword(const std::string& name) {
    return getKeywordTokenKind(name).has_value();
}

} // namespace axiom
