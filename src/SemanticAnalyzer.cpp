#include "SemanticAnalyzer.h"

SemanticAnalyzer::SemanticAnalyzer(const Array<Token>& tokens, const ParseTree& tree,
                                   const LexemeTable& lexemes, Diagnostics& diagnostics)
    : tokens_(tokens), tree_(tree), lexemes_(lexemes), diagnostics_(diagnostics) {
    for (Index i = 0; i < lexemes_.size(); ++i) {
        variables_.push(Kind::Invalid);
    }
    for (Index i = 0; i < tree_.size(); ++i) {
        nodeTypes_.push(Kind::Invalid);
    }
}

const Token* SemanticAnalyzer::terminal(Index node) const {
    return node != none && tree_[node].token != none ? &tokens_[tree_[node].token] : nullptr;
}

const Token* SemanticAnalyzer::value(Index node) const {
    return terminal(tree_.child(node));
}

Kind SemanticAnalyzer::declaredType(Index node) const {
    const Token* token = value(node);
    return token == nullptr ? Kind::Invalid : token->kind;
}

Kind SemanticAnalyzer::variableType(Index id) {
    const Token* name = value(id);
    if (name == nullptr) {
        return Kind::Invalid;
    }
    const Kind type = variables_[name->lexeme];
    if (type == Kind::Invalid) {
        diagnostics_.add(Stage::Semantic, *name, "Переменная не объявлена");
    }
    return type;
}

void SemanticAnalyzer::declaration(Index node) {
    const Kind type = declaredType(tree_.child(node));
    if (type == Kind::Invalid) {
        return;
    }
    for (Index list = tree_.child(node, 1); list != none; list = tree_.child(list, 2)) {
        const Token* name = value(tree_.child(list));
        if (name == nullptr) {
            continue;
        }
        Kind& stored = variables_[name->lexeme];
        if (stored != Kind::Invalid) {
            diagnostics_.add(Stage::Semantic, *name, "Повторное объявление переменной");
        } else {
            stored = type;
        }
    }
}

void SemanticAnalyzer::assignment(Index node) {
    const Kind target = variableType(tree_.child(node));
    const Kind result = expression(tree_.child(node, 2));
    const Token* equal = terminal(tree_.child(node, 1));
    if (equal != nullptr && isType(target) && isType(result) && target != result) {
        diagnostics_.add(Stage::Semantic, *equal, target == Kind::Int
            ? "Несовместимые типы при присваивании. Слева int, справа float"
            : "Несовместимые типы при присваивании. Слева float, справа int");
    }
}

void SemanticAnalyzer::functionReturn(Index node) {
    const Index id = tree_.child(node, 1);
    const Kind result = variableType(id);
    if (isType(functionType_) && isType(result) && functionType_ != result) {
        diagnostics_.add(Stage::Semantic, *value(id), functionType_ == Kind::Int
            ? "Функция возвращает int, а переменная в return имеет тип float"
            : "Функция возвращает float, а переменная в return имеет тип int");
    }
}

Kind SemanticAnalyzer::simpleType(Index node) {
    const Index first = tree_.child(node);
    const Token* opening = terminal(first);
    if (opening == nullptr) {
        return nodeTypes_[first];
    }
    if (opening->kind == Kind::LParen) {
        return nodeTypes_[tree_.child(node, 1)];
    }
    if (opening->kind != Kind::Itof && opening->kind != Kind::Ftoi) {
        return Kind::Invalid;
    }
    const Kind argument = nodeTypes_[tree_.child(node, 2)];
    if (!isType(argument)) {
        return Kind::Invalid;
    }
    const bool toFloat = opening->kind == Kind::Itof;
    if (argument != (toFloat ? Kind::Int : Kind::Float)) {
        diagnostics_.add(Stage::Semantic, *opening, toFloat
            ? "itof принимает int. Тип аргумента float"
            : "ftoi принимает float. Тип аргумента int");
        return Kind::Invalid;
    }
    return toFloat ? Kind::Float : Kind::Int;
}

Kind SemanticAnalyzer::binaryType(Index node) {
    const Kind left = nodeTypes_[tree_.child(node)];
    const Token* op = terminal(tree_.child(node, 1));
    if (op == nullptr) {
        return left;
    }
    const Kind right = nodeTypes_[tree_.child(node, 2)];
    if (!isType(left) || !isType(right)) {
        return Kind::Invalid;
    }
    if (left != right) {
        diagnostics_.add(Stage::Semantic, *op, left == Kind::Int
            ? "Операнды должны иметь одинаковый тип. Слева int, справа float"
            : "Операнды должны иметь одинаковый тип. Слева float, справа int");
        return Kind::Invalid;
    }
    return left;
}

Kind SemanticAnalyzer::expression(Index root) {
    for (Index node = tree_.firstPostorder(root); node != none;
         node = tree_.nextPostorder(node, root)) {
        switch (tree_[node].symbol) {
        case Symbol::Id:
            nodeTypes_[node] = variableType(node);
            break;
        case Symbol::Const:
            nodeTypes_[node] = value(node)->kind == Kind::Integer ? Kind::Int : Kind::Float;
            break;
        case Symbol::SimpleExpr:
            nodeTypes_[node] = simpleType(node);
            break;
        case Symbol::Expr:
            nodeTypes_[node] = binaryType(node);
            break;
        default:
            break;
        }
    }
    return nodeTypes_[root];
}

void SemanticAnalyzer::analyze() {
    constexpr Index root = 0;
    const Index begin = tree_.child(root);
    functionType_ = declaredType(tree_.child(begin));
    for (Index node = tree_.firstPostorder(root); node != none;
         node = tree_.nextPostorder(node, root)) {
        switch (tree_[node].symbol) {
        case Symbol::Descr: declaration(node); break;
        case Symbol::Op: assignment(node); break;
        case Symbol::End: functionReturn(node); break;
        default: break;
        }
    }
}

void SemanticAnalyzer::printExpression(std::ostream& out, Index root) const {
    for (Index node = tree_.firstPostorder(root); node != none;
         node = tree_.nextPostorder(node, root)) {
        const Token* item = nullptr;
        switch (tree_[node].symbol) {
        case Symbol::Id:
        case Symbol::Const:
            item = value(node);
            break;
        case Symbol::Expr:
            item = terminal(tree_.child(node, 1));
            break;
        case Symbol::SimpleExpr:
            item = value(node);
            if (item != nullptr && item->kind != Kind::Itof && item->kind != Kind::Ftoi) {
                item = nullptr;
            }
            break;
        default:
            break;
        }
        if (item != nullptr) {
            lexemes_.write(out, item->lexeme);
            out << ' ';
        }
    }
}

void SemanticAnalyzer::printDeclaration(std::ostream& out, Index node) const {
    const Kind type = declaredType(tree_.child(node));
    for (Index list = tree_.child(node, 1); list != none; list = tree_.child(list, 2)) {
        lexemes_.write(out, value(tree_.child(list))->lexeme);
        out << ' ' << kindName(type) << " DECL\n";
    }
}

void SemanticAnalyzer::printPostfix(std::ostream& out) const {
    constexpr Index root = 0;
    for (Index node = tree_.firstPostorder(root); node != none;
         node = tree_.nextPostorder(node, root)) {
        switch (tree_[node].symbol) {
        case Symbol::Begin:
            lexemes_.write(out, value(tree_.child(tree_.child(node, 1)))->lexeme);
            out << ' ' << kindName(functionType_) << " FUNC\n";
            break;
        case Symbol::Descr:
            printDeclaration(out, node);
            break;
        case Symbol::Op:
            lexemes_.write(out, value(tree_.child(node))->lexeme);
            out << ' ';
            printExpression(out, tree_.child(node, 2));
            out << "=\n";
            break;
        case Symbol::End:
            lexemes_.write(out, value(tree_.child(node, 1))->lexeme);
            out << " return\nEND\n";
            break;
        default:
            break;
        }
    }
}
