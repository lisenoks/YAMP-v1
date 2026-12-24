#include "Lexer.h"

namespace {
bool isLetter(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool isDigit(int c) { return c >= '0' && c <= '9'; }

bool isLexemeCharacter(int c) {
    return isLetter(c) || isDigit(c) || c == '_' || c == '.';
}

bool isSpace(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

Kind punctuation(int c) {
    switch (c) {
    case '+': return Kind::Plus;
    case '-': return Kind::Minus;
    case '=': return Kind::Assign;
    case ',': return Kind::Comma;
    case ';': return Kind::Semicolon;
    case '(': return Kind::LParen;
    case ')': return Kind::RParen;
    case '{': return Kind::LBrace;
    case '}': return Kind::RBrace;
    default: return Kind::Invalid;
    }
}

Kind wordKind(const Array<char>& text) {
    const Kind reserved[] = {Kind::Int, Kind::Float, Kind::Return, Kind::Itof, Kind::Ftoi};
    for (Kind kind : reserved) {
        const char* spelling = kindName(kind);
        Index i = 0;
        while (i < text.size() && spelling[i] != '\0' && text[i] == spelling[i]) {
            ++i;
        }
        if (i == text.size() && spelling[i] == '\0') {
            return kind;
        }
    }
    return Kind::Identifier;
}
}

Lexer::Lexer(std::istream& source, LexemeTable& lexemes, Diagnostics& diagnostics)
    : source_(source), lexemes_(lexemes), diagnostics_(diagnostics), current_(source_.get()) {}

void Lexer::advance() {
    if (current_ == '\r') {
        ++location_.line;
        location_.column = 1;
    } else if (current_ == '\n') {
        if (!afterCarriageReturn_) {
            ++location_.line;
        }
        location_.column = 1;
    } else {
        ++location_.column;
    }
    afterCarriageReturn_ = current_ == '\r';
    current_ = source_.get();
}

Lexer::State Lexer::transition(State state, int c) {
    switch (state) {
    case State::Start:
        if (isLetter(c)) return State::Word;
        if (isDigit(c)) return State::Integer;
        return c == '.' ? State::BadNumber : State::BadWord;
    case State::Word:
        return isLetter(c) ? State::Word : State::BadWord;
    case State::Integer:
        if (isDigit(c)) return State::Integer;
        return c == '.' ? State::AfterDot : State::BadNumber;
    case State::AfterDot:
    case State::Fraction:
        return isDigit(c) ? State::Fraction : State::BadNumber;
    case State::BadWord:
    case State::BadNumber:
        return state;
    }
    return State::BadWord;
}

Token Lexer::finish(Kind kind, const Array<char>& text, Location location) {
    return {kind, lexemes_.intern(kind, &text[0], text.size()), location};
}

Token Lexer::next() {
    const bool mayHaveBom = atStart_;
    atStart_ = false;
    while (isSpace(current_)) {
        advance();
    }
    const Location start = location_;
    if (current_ == std::istream::traits_type::eof()) {
        return {Kind::Eof, none, start};
    }

    Array<char> text;
    if (!isLexemeCharacter(current_)) {
        const Kind kind = punctuation(current_);
        const int first = current_;
        text.push(static_cast<char>(current_));
        advance();
        // Недопустимый UTF-8 символ выводится одним фрагментом.
        int continuation = 0;
        if (first >= 0xC2 && first <= 0xDF) continuation = 1;
        if (first >= 0xE0 && first <= 0xEF) continuation = 2;
        if (first >= 0xF0 && first <= 0xF4) continuation = 3;
        while (continuation > 0 && current_ >= 0x80 && current_ <= 0xBF) {
            text.push(static_cast<char>(current_));
            advance();
            --location_.column;
            --continuation;
        }
        // BOM в самом начале файла относится к кодировке, а не к языку.
        if (mayHaveBom && start.line == 1 && start.column == 1 && text.size() == 3 &&
            first == 0xEF && static_cast<unsigned char>(text[1]) == 0xBB &&
            static_cast<unsigned char>(text[2]) == 0xBF) {
            location_.column = 1;
            return next();
        }
        const Token token = finish(kind, text, start);
        if (kind == Kind::Invalid) {
            diagnostics_.add(Stage::Lexical, token, "Символ не предусмотрен алфавитом языка");
        }
        return token;
    }

    State state = State::Start;
    while (isLexemeCharacter(current_)) {
        state = transition(state, current_);
        text.push(static_cast<char>(current_));
        advance();
    }

    switch (state) {
    case State::Word: return finish(wordKind(text), text, start);
    case State::Integer: return finish(Kind::Integer, text, start);
    case State::Fraction: return finish(Kind::Real, text, start);
    default:
        const Token token = finish(Kind::Invalid, text, start);
        const char* message = state == State::BadWord
            ? "Идентификатор должен состоять только из латинских букв"
            : "Ожидалась целая константа или две группы цифр, разделённые точкой";
        diagnostics_.add(Stage::Lexical, token, message);
        return token;
    }
}
