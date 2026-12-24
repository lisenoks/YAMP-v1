#pragma once

#include "LexemeTable.h"

enum class Symbol {
    Function, Begin, End, FunctionName, Descriptions, Operators, Descr, VarList,
    Type, Op, SimpleExpr, Expr, Id, Const, Terminal, Missing, Unparsed
};

class ParseTree {
public:
    struct Node {
        Symbol symbol = Symbol::Missing;
        Index parent = none;
        Index first = none;
        Index last = none;
        Index next = none;
        Index token = none;
        const char* expected = nullptr;
    };

    Index add(Index parent, Symbol symbol, Index token = none, const char* expected = nullptr);
    Index child(Index node, Index position = 0) const;
    Index size() const { return nodes_.size(); }
    const Node& operator[](Index node) const { return nodes_[node]; }
    Index firstPostorder(Index node) const;
    Index nextPostorder(Index node, Index root) const;
    void print(std::ostream& out, const Array<Token>& tokens, const LexemeTable& lexemes) const;

private:
    Array<Node> nodes_;
};
