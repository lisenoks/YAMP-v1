#pragma once

#include <istream>

#include "Diagnostics.h"

class Lexer {
public:
    Lexer(std::istream& source, LexemeTable& lexemes, Diagnostics& diagnostics);
    Token next();

private:
    enum class State { Start, Word, Integer, AfterDot, Fraction, BadWord, BadNumber };
    static State transition(State state, int character);

    std::istream& source_;
    LexemeTable& lexemes_;
    Diagnostics& diagnostics_;
    int current_;
    Location location_;
    bool afterCarriageReturn_ = false;
    bool atStart_ = true;

    void advance();
    Token finish(Kind kind, const Array<char>& text, Location location);
};
