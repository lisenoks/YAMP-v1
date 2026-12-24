#pragma once

#include <cstddef>
#include <ostream>

using Index = std::size_t;
constexpr Index none = static_cast<Index>(-1);

enum class Kind {
    Int, Float, Return, Itof, Ftoi, Identifier, Integer, Real,
    Plus, Minus, Assign, Comma, Semicolon, LParen, RParen, LBrace, RBrace,
    Invalid, Eof
};

struct Location {
    Index line = 1;
    Index column = 1;
};

struct Token {
    Kind kind = Kind::Eof;
    Index lexeme = none;
    Location location;
};

inline const char* kindName(Kind kind) {
    switch (kind) {
    case Kind::Int: return "int";
    case Kind::Float: return "float";
    case Kind::Return: return "return";
    case Kind::Itof: return "itof";
    case Kind::Ftoi: return "ftoi";
    case Kind::Identifier: return "id_name";
    case Kind::Integer: return "int_num";
    case Kind::Real: return "float_num";
    case Kind::Plus: return "+";
    case Kind::Minus: return "-";
    case Kind::Assign: return "=";
    case Kind::Comma: return ",";
    case Kind::Semicolon: return ";";
    case Kind::LParen: return "(";
    case Kind::RParen: return ")";
    case Kind::LBrace: return "{";
    case Kind::RBrace: return "}";
    case Kind::Invalid: return "некорректная лексема";
    case Kind::Eof: return "конец файла";
    }
    return "?";
}

inline const char* categoryName(Kind kind) {
    switch (kind) {
    case Kind::Int: case Kind::Float: case Kind::Return: case Kind::Itof: case Kind::Ftoi:
        return "ключевое слово";
    case Kind::Identifier: return "идентификатор";
    case Kind::Integer: return "целая константа";
    case Kind::Real: return "вещественная константа";
    case Kind::Plus: case Kind::Minus: case Kind::Assign: return "оператор";
    case Kind::Invalid: return "ошибочный фрагмент";
    default: return "разделитель";
    }
}

inline std::ostream& operator<<(std::ostream& out, Location location) {
    return out << location.line << ':' << location.column;
}

inline bool isType(Kind kind) {
    return kind == Kind::Int || kind == Kind::Float;
}
