#ifndef AXIOM_KEYWORDS_H
#define AXIOM_KEYWORDS_H

#include <string_view>
#include <optional>

namespace axiom {

struct KeywordEntry {
    const char* Name;
    int TokenKind;
};

inline constexpr KeywordEntry Keywords[] = {
    // Control Flow
    {"if", 1}, {"else", 2}, {"when", 3}, {"match", 4},
    {"for", 5}, {"while", 6}, {"do", 7}, {"switch", 8},
    {"case", 9}, {"break", 10}, {"continue", 11}, {"return", 12},
    {"yield", 13}, {"goto", 14},
    
    // OOP
    {"class", 15}, {"interface", 16}, {"impl", 17}, {"extends", 18}, {"implements", 19},
    {"public", 20}, {"private", 21}, {"protected", 22},
    {"final", 23}, {"override", 24}, {"virtual", 25}, {"abstract", 26},
    {"static", 27}, {"this", 28}, {"super", 29}, {"new", 30}, {"delete", 31}, {"self", 32},
    
    // Modules
    {"module", 33}, {"export", 34}, {"import", 35}, {"as", 36}, {"from", 37}, {"pub", 38}, {"use", 39},
    
    // Types
    {"type", 40}, {"enum", 41}, {"struct", 42}, {"trait", 43},
    {"where", 44}, {"is", 45}, {"as", 46}, {"cast", 47},
    {"typeof", 48}, {"sizeof", 49}, {"instanceof", 50},
    {"null", 51}, {"nil", 52}, {"void", 53}, {"never", 54}, {"any", 55},
    
    // Memory
    {"safe", 56}, {"unsafe", 57}, {"mut", 58}, {"ref", 59},
    {"move", 60}, {"copy", 61}, {"borrow", 62}, {"own", 63},
    {"raw", 64}, {"pin", 65}, {"alloc", 66}, {"dealloc", 67},
    {"drop", 68}, {"clone", 69}, {"default", 70},
    
    // Concurrency
    {"task", 71}, {"actor", 72}, {"spawn", 73}, {"await", 74},
    {"async", 75}, {"sync", 76}, {"mutex", 77}, {"channel", 78},
    {"send", 79}, {"receive", 80}, {"select", 81}, {"lock", 82}, {"unlock", 83}, {"thread", 84},
    
    // Contracts
    {"requires", 85}, {"ensures", 86}, {"invariant", 87},
    {"pre", 88}, {"post", 89}, {"contract", 90}, {"assert", 91}, {"assume", 92}, {"proof", 93},
    
    // Functional
    {"map", 94}, {"filter", 95}, {"reduce", 96}, {"fold", 97},
    {"flatmap", 98}, {"compose", 99}, {"pipe", 100}, {"curry", 101}, {"partial", 102},
    
    // Error handling
    {"try", 103}, {"catch", 104}, {"finally", 105}, {"throw", 106},
    {"throws", 107}, {"rethrow", 108}, {"Result", 109}, {"Option", 110},
    {"Ok", 111}, {"Err", 112}, {"Some", 113}, {"None", 114},
    
    // Other
    {"true", 115}, {"false", 116},
    {"and", 117}, {"or", 118}, {"not", 119}, {"xor", 120},
    {"in", 121}, {"notin", 122}, {"isnot", 123},
    {"const", 124}, {"constexpr", 125}, {"consteval", 126},
    {"inline", 127}, {"noexcept", 128}, {"operator", 129}, {"friend", 130},
    {"using", 131}, {"alias", 132}, {"namespace", 133}, {"template", 134},
    
    // Annotations
    {"@complexity", 135}, {"@time", 136}, {"@space", 137},
    {"@inline", 138}, {"@noinline", 139}, {"@export", 140}, {"@deprecated", 141},
    {"@unsafe", 142}, {"@pure", 143}, {"@virtual", 144}, {"@override", 145}
};

inline std::optional<int> getKeywordTokenKind(std::string_view name) {
    for (const auto& kw : Keywords) {
        if (kw.Name == name) {
            return kw.TokenKind;
        }
    }
    return std::nullopt;
}

inline const char* getKeywordName(int tokenKind) {
    for (const auto& kw : Keywords) {
        if (kw.TokenKind == tokenKind) {
            return kw.Name;
        }
    }
    return nullptr;
}

} // namespace axiom

#endif // AXIOM_KEYWORDS_H
