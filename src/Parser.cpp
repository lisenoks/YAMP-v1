#include "Parser.h"

Parser::Parser(const Array<Token>& tokens, ParseTree& tree, Diagnostics& diagnostics)
    : tokens_(tokens), tree_(tree), diagnostics_(diagnostics) {}

bool Parser::atEndOfBody() const {
    return kind() == Kind::Return || kind() == Kind::RBrace || kind() == Kind::Eof;
}

bool Parser::startsAssignment() const {
    return kind() == Kind::Identifier && tokens_[position_ + 1].kind == Kind::Assign;
}

void Parser::take(Index parent) {
    tree_.add(parent, Symbol::Terminal, position_++);
}

void Parser::missing(Index parent, const char* expected) {
    diagnostics_.add(Stage::Syntax, tokens_[position_], "Ожидался элемент", expected);
    tree_.add(parent, Symbol::Missing, none, expected);
}

bool Parser::expect(Index parent, Kind expected) {
    if (kind() != expected) {
        missing(parent, kindName(expected));
        return false;
    }
    take(parent);
    return true;
}

void Parser::skipStatement(Index parent) {
    if (atEndOfBody() || isType(kind()) || startsAssignment()) {
        return;
    }
    const Index skipped = tree_.add(parent, Symbol::Unparsed);
    while (!atEndOfBody() && !isType(kind()) && !startsAssignment()) {
        const Kind previous = kind();
        take(skipped);
        if (previous == Kind::Semicolon) {
            break;
        }
    }
}

void Parser::finishStatement(Index parent) {
    if (!expect(parent, Kind::Semicolon)) {
        skipStatement(parent);
    }
}

void Parser::type(Index parent) {
    const Index node = tree_.add(parent, Symbol::Type);
    if (isType(kind())) {
        take(node);
    } else {
        missing(node, "int или float");
    }
}

void Parser::id(Index parent) {
    const Index node = tree_.add(parent, Symbol::Id);
    expect(node, Kind::Identifier);
}

void Parser::begin(Index parent) {
    const Index node = tree_.add(parent, Symbol::Begin);
    type(node);
    id(tree_.add(node, Symbol::FunctionName));
    expect(node, Kind::LParen);
    expect(node, Kind::RParen);
    if (!expect(node, Kind::LBrace) &&
        !atEndOfBody() && !isType(kind()) && !startsAssignment()) {
        const Index skipped = tree_.add(node, Symbol::Unparsed);
        while (kind() != Kind::LBrace && !atEndOfBody() &&
               !isType(kind()) && !startsAssignment()) {
            take(skipped);
        }
        if (kind() == Kind::LBrace) {
            take(node);
        }
    }
}

void Parser::declaration(Index parent) {
    const Index node = tree_.add(parent, Symbol::Descr);
    type(node);
    Index list = tree_.add(node, Symbol::VarList);
    while (true) {
        if (startsAssignment()) {
            const Index absent = tree_.add(list, Symbol::Id);
            missing(absent, kindName(Kind::Identifier));
            break;
        }
        id(list);
        if (kind() == Kind::Comma) {
            take(list);
        } else if (kind() == Kind::Identifier && !startsAssignment()) {
            missing(list, ",");
        } else {
            break;
        }
        list = tree_.add(list, Symbol::VarList);
    }
    finishStatement(node);
}

void Parser::descriptions(Index parent) {
    Index list = tree_.add(parent, Symbol::Descriptions);
    bool hasDeclaration = false;
    while (!atEndOfBody() && !startsAssignment()) {
        if (isType(kind())) {
            if (hasDeclaration) {
                list = tree_.add(list, Symbol::Descriptions);
            }
            declaration(list);
            hasDeclaration = true;
        } else if (kind() == Kind::Identifier) {
            // Сохраняем оператор, даже если в нём пропущен знак присваивания.
            break;
        } else {
            missing(list, "объявление или оператор присваивания");
            skipStatement(list);
        }
    }
    if (!hasDeclaration) {
        missing(list, "хотя бы одно объявление переменных");
    }
}

void Parser::expression(Index parent) {
    // В стеке только незакрытые SimpleExpr. Цепочка Expr строится вправо
    // сразу в дереве и собственной рекурсии не требует.
    Array<Index> groups;
    Index expr = tree_.add(parent, Symbol::Expr);
    while (true) {
        const Index simple = tree_.add(expr, Symbol::SimpleExpr);
        const Kind first = kind();
        if (first == Kind::Identifier && !startsAssignment()) {
            id(simple);
        } else if (first == Kind::Integer || first == Kind::Real) {
            take(tree_.add(simple, Symbol::Const));
        } else if (first == Kind::LParen || first == Kind::Itof || first == Kind::Ftoi) {
            if (first != Kind::LParen) {
                take(simple);
            }
            expect(simple, Kind::LParen);
            groups.push(simple);
            expr = tree_.add(simple, Symbol::Expr);
            continue;
        } else {
            missing(simple, "идентификатор, константа, скобочное выражение, itof или ftoi");
            if (first == Kind::Invalid) {
                take(tree_.add(simple, Symbol::Unparsed));
            }
        }

        while (kind() != Kind::Plus && kind() != Kind::Minus) {
            if (groups.size() == 0) {
                return;
            }
            const Index enclosing = groups.back();
            groups.pop();
            expect(enclosing, Kind::RParen);
            expr = tree_[enclosing].parent;
        }
        take(expr);
        expr = tree_.add(expr, Symbol::Expr);
    }
}

void Parser::assignment(Index parent) {
    const Index node = tree_.add(parent, Symbol::Op);
    id(node);
    expect(node, Kind::Assign);
    expression(node);
    finishStatement(node);
}

void Parser::operators(Index parent) {
    Index list = tree_.add(parent, Symbol::Operators);
    bool hasAssignment = false;
    while (!atEndOfBody()) {
        if (kind() == Kind::Identifier) {
            if (hasAssignment) {
                list = tree_.add(list, Symbol::Operators);
            }
            assignment(list);
            hasAssignment = true;
        } else if (isType(kind())) {
            missing(list, "присваивание или return (объявления допустимы только до операторов)");
            const Index skipped = tree_.add(list, Symbol::Unparsed);
            take(skipped);
            skipStatement(skipped);
        } else {
            missing(list, "присваивание или return");
            skipStatement(list);
        }
    }
    if (!hasAssignment) {
        missing(list, "хотя бы один оператор присваивания");
    }
}

void Parser::end(Index parent) {
    const Index node = tree_.add(parent, Symbol::End);
    expect(node, Kind::Return);
    id(node);
    finishStatement(node);
    expect(node, Kind::RBrace);
}

void Parser::parse() {
    const Index root = tree_.add(none, Symbol::Function);
    begin(root);
    descriptions(root);
    operators(root);
    end(root);
    if (kind() != Kind::Eof) {
        missing(root, "конец файла после закрывающей скобки функции");
        const Index skipped = tree_.add(root, Symbol::Unparsed);
        while (kind() != Kind::Eof) {
            take(skipped);
        }
    }
}
