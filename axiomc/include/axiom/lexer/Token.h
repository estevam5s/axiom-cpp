#ifndef AXIOM_TOKEN_H
#define AXIOM_TOKEN_H

#include <string>
#include <variant>
#include <optional>
#include <vector>
#include <cstddef>

namespace axiom {

enum class TokenKind {
    // End of file
    Eof,
    
    // Identifiers
    Identifier,
    
    // Literals
    IntegerLiteral,
    FloatLiteral,
    StringLiteral,
    CharLiteral,
    BooleanLiteral,
    
    // Keywords - Control Flow
    Kw_if, Kw_else, Kw_when, Kw_match,
    Kw_for, Kw_while, Kw_do, Kw_switch,
    Kw_case, Kw_break, Kw_continue, Kw_return,
    Kw_yield, Kw_goto,
    
    // Keywords - OOP
    Kw_class, Kw_interface, Kw_impl, Kw_extends, Kw_implements,
    Kw_public, Kw_private, Kw_protected,
    Kw_final, Kw_override, Kw_virtual, Kw_abstract,
    Kw_static, Kw_this, Kw_super, Kw_new, Kw_delete, Kw_self,
    
    // Keywords - Modules
    Kw_module, Kw_export, Kw_import, Kw_as, Kw_from, Kw_pub, Kw_use,
    
    // Keywords - Types
    Kw_type, Kw_enum, Kw_struct, Kw_trait,
    Kw_where, Kw_is, Kw_as_cast, Kw_cast,
    Kw_typeof, Kw_sizeof, Kw_instanceof,
    Kw_null, Kw_nil, Kw_void, Kw_never, Kw_any,
    
    // Keywords - Memory
    Kw_safe, Kw_unsafe, Kw_mut, Kw_ref,
    Kw_move, Kw_copy, Kw_borrow, Kw_own,
    Kw_raw, Kw_pin, Kw_alloc, Kw_dealloc,
    Kw_drop, Kw_clone, Kw_default,
    
    // Keywords - Concurrency
    Kw_task, Kw_actor, Kw_spawn, Kw_await,
    Kw_async, Kw_sync, Kw_mutex, Kw_channel,
    Kw_send, Kw_receive, Kw_select, Kw_lock, Kw_unlock, Kw_thread,
    
    // Keywords - Contracts
    Kw_requires, Kw_ensures, Kw_invariant,
    Kw_pre, Kw_post, Kw_contract, Kw_assert, Kw_assume, Kw_proof,
    
    // Keywords - Functional
    Kw_map, Kw_filter, Kw_reduce, Kw_fold,
    Kw_flatmap, Kw_compose, Kw_pipe, Kw_curry, Kw_partial,
    
    // Keywords - Error handling
    Kw_try, Kw_catch, Kw_finally, Kw_throw,
    Kw_throws, Kw_rethrow, Kw_Result, Kw_Option,
    Kw_Ok, Kw_Err, Kw_Some, Kw_None,
    
    // Keywords - Other
    Kw_true, Kw_false,
    Kw_and, Kw_or, Kw_not, Kw_xor,
    Kw_in, Kw_notin, Kw_isnot,
    Kw_const, Kw_constexpr, Kw_consteval,
    Kw_inline, Kw_noexcept, Kw_operator, Kw_friend,
    Kw_using, Kw_alias, Kw_namespace, Kw_template,
    
    // Annotations
    Ann_complexity, Ann_time, Ann_space,
    Ann_inline, Ann_noinline, Ann_export, Ann_deprecated,
    Ann_unsafe, Ann_pure, Ann_virtual, Ann_override,
    
    // Operators
    Op_plus, Op_minus, Op_star, Op_slash, Op_percent,
    Op_amp, Op_pipe, Op_caret, Op_tilde, Op_bang,
    Op_eq, Op_plus_eq, Op_minus_eq, Op_star_eq, Op_slash_eq,
    Op_percent_eq, Op_amp_eq, Op_pipe_eq, Op_caret_eq,
    Op_eq_eq, Op_bang_eq, Op_lt, Op_gt, Op_le, Op_ge,
    Op_lsh, Op_rsh, Op_lsh_eq, Op_rsh_eq,
    Op_plus_plus, Op_minus_minus,
    Op_arrow, Op_dot, Op_quest, Op_colon,
    Op_scope, Op_comma, Op_semicolon,
    
    // Punctuation
    L_paren, R_paren,
    L_brace, R_brace,
    L_bracket, R_bracket,
    
    // Special
    Unknown,
    Comment,
    Whitespace
};

struct Location {
    std::string Filename;
    int Line;
    int Column;
    int Offset;
    
    Location() : Line(1), Column(1), Offset(0) {}
    
    std::string toString() const {
        return Filename + ":" + std::to_string(Line) + ":" + std::to_string(Column);
    }
};

struct Token {
    TokenKind Kind;
    Location Start;
    Location End;
    std::variant<
        std::monostate,
        std::string,
        int64_t,
        double,
        bool,
        char
    > Value;
    
    Token() : Kind(TokenKind::Eof) {}
    
    Token(TokenKind kind, Location start, Location end) 
        : Kind(kind), Start(start), End(end) {}
    
    bool isKeyword() const;
    bool isOperator() const;
    bool isLiteral() const;
    bool isIdentifier() const;
    
    std::string_view getLexeme() const;
    std::string getKindName() const;
};

class SourceManager {
private:
    std::string Filename;
    std::string Source;
    std::vector<size_t> LineOffsets;
    
public:
    SourceManager() = default;
    
    bool loadFile(const std::string& filename);
    void setSource(const std::string& source, const std::string& filename = "<stdin>");
    
    char getChar(size_t offset) const;
    char peekChar(size_t offset = 1) const;
    bool isEof(size_t offset = 0) const;
    
    size_t getLength() const { return Source.size(); }
    const std::string& getSource() const { return Source; }
    const std::string& getFilename() const { return Filename; }
    
    Location getLocation(size_t offset) const;
    size_t getOffset(const Location& loc) const;
    
    std::string getText(const Location& start, const Location& end) const;
    std::string getText(size_t start, size_t end) const;
};

} // namespace axiom

#endif // AXIOM_TOKEN_H
