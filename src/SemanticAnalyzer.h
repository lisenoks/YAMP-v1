#pragma once

#include "Diagnostics.h"
#include "ParseTree.h"

class SemanticAnalyzer {
public:
    SemanticAnalyzer(const Array<Token>& tokens, const ParseTree& tree,
                     const LexemeTable& lexemes, Diagnostics& diagnostics);
    void analyze();
    void printPostfix(std::ostream& out) const;

private:
    const Array<Token>& tokens_;
    const ParseTree& tree_;
    const LexemeTable& lexemes_;
    Diagnostics& diagnostics_;
    Array<Kind> variables_;
    Array<Kind> nodeTypes_;
    Kind functionType_ = Kind::Invalid;

    const Token* terminal(Index node) const;
    const Token* value(Index node) const;
    Kind declaredType(Index node) const;
    Kind variableType(Index id);
    void declaration(Index node);
    void assignment(Index node);
    void functionReturn(Index node);
    Kind expression(Index root);
    Kind simpleType(Index node);
    Kind binaryType(Index node);

    void printExpression(std::ostream& out, Index root) const;
    void printDeclaration(std::ostream& out, Index node) const;
};
