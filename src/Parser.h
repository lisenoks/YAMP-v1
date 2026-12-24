#pragma once

#include "Diagnostics.h"
#include "ParseTree.h"

class Parser {
public:
    Parser(const Array<Token>& tokens, ParseTree& tree, Diagnostics& diagnostics);
    void parse();

private:
    const Array<Token>& tokens_;
    ParseTree& tree_;
    Diagnostics& diagnostics_;
    Index position_ = 0;

    Kind kind() const { return tokens_[position_].kind; }
    bool atEndOfBody() const;
    bool startsAssignment() const;
    void take(Index parent);
    void missing(Index parent, const char* expected);
    bool expect(Index parent, Kind expected);
    void skipStatement(Index parent);
    void finishStatement(Index parent);

    void begin(Index parent);
    void end(Index parent);
    void descriptions(Index parent);
    void operators(Index parent);
    void declaration(Index parent);
    void assignment(Index parent);
    void type(Index parent);
    void id(Index parent);
    void expression(Index parent);
};
