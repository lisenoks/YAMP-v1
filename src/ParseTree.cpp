#include "ParseTree.h"

namespace {
const char* symbolName(Symbol symbol) {
    switch (symbol) {
    case Symbol::Function: return "Function";
    case Symbol::Begin: return "Begin";
    case Symbol::End: return "End";
    case Symbol::FunctionName: return "FunctionName";
    case Symbol::Descriptions: return "Descriptions";
    case Symbol::Operators: return "Operators";
    case Symbol::Descr: return "Descr";
    case Symbol::VarList: return "VarList";
    case Symbol::Type: return "Type";
    case Symbol::Op: return "Op";
    case Symbol::SimpleExpr: return "SimpleExpr";
    case Symbol::Expr: return "Expr";
    case Symbol::Id: return "Id";
    case Symbol::Const: return "Const";
    case Symbol::Unparsed: return "Пропущенные токены";
    default: return "";
    }
}
}

Index ParseTree::add(Index parent, Symbol symbol, Index token, const char* expected) {
    const Index index = nodes_.push({symbol, parent, none, none, none, token, expected});
    if (parent != none) {
        Node& owner = nodes_[parent];
        if (owner.first == none) {
            owner.first = index;
        } else {
            nodes_[owner.last].next = index;
        }
        owner.last = index;
    }
    return index;
}

Index ParseTree::child(Index node, Index position) const {
    if (node == none) {
        return none;
    }
    Index result = nodes_[node].first;
    while (position > 0 && result != none) {
        result = nodes_[result].next;
        --position;
    }
    return result;
}

Index ParseTree::firstPostorder(Index node) const {
    while (nodes_[node].first != none) {
        node = nodes_[node].first;
    }
    return node;
}

Index ParseTree::nextPostorder(Index node, Index root) const {
    if (node == root) {
        return none;
    }
    const Index sibling = nodes_[node].next;
    return sibling == none ? nodes_[node].parent : firstPostorder(sibling);
}

void ParseTree::print(std::ostream& out, const Array<Token>& tokens, const LexemeTable& lexemes) const {
    Index node = 0;
    Index depth = 0;
    while (node != none) {
        for (Index level = 0; level < depth; ++level) {
            out << "  ";
        }
        const Node& item = nodes_[node];
        if (item.symbol == Symbol::Terminal) {
            const Token& token = tokens[item.token];
            out << kindName(token.kind) << " \"";
            lexemes.write(out, token.lexeme);
            out << "\" [" << token.location << ']';
        } else if (item.symbol == Symbol::Missing) {
            out << "[ожидалось " << item.expected << ']';
        } else {
            out << symbolName(item.symbol);
        }
        out << '\n';

        if (item.first != none) {
            node = item.first;
            ++depth;
            continue;
        }
        while (nodes_[node].next == none && nodes_[node].parent != none) {
            node = nodes_[node].parent;
            --depth;
        }
        node = nodes_[node].next;
    }
}
