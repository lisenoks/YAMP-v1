#pragma once

#include "LexemeTable.h"

enum class Stage { Lexical, Syntax, Semantic };

class Diagnostics {
public:
    void add(Stage stage, Token token, const char* message, const char* expected = nullptr) {
        items_.push({stage, token, message, expected});
        ++counts_[static_cast<Index>(stage)];
    }

    Index count(Stage stage) const { return counts_[static_cast<Index>(stage)]; }

    void print(std::ostream& out, const LexemeTable& lexemes) const {
        const char* names[] = {"Лексическая", "Синтаксическая", "Семантическая"};
        for (Index i = 0; i < items_.size(); ++i) {
            const Item& item = items_[i];
            out << names[static_cast<Index>(item.stage)] << " ошибка | "
                << item.token.location << " | " << item.message;
            if (item.expected != nullptr) {
                out << " «" << item.expected << "»";
            }
            out << ". ";
            if (item.stage == Stage::Syntax) {
                out << "Обнаружено ";
            } else {
                out << "Фрагмент ";
            }
            if (item.token.kind == Kind::Eof) {
                out << kindName(Kind::Eof);
            } else {
                out << '"';
                lexemes.write(out, item.token.lexeme);
                out << "\" (" << kindName(item.token.kind) << ')';
            }
            out << '\n';
        }
        if (items_.size() == 0) {
            out << "Ошибок нет.\n";
        }
    }

private:
    struct Item {
        Stage stage = Stage::Lexical;
        Token token;
        const char* message = nullptr;
        const char* expected = nullptr;
    };

    Array<Item> items_;
    Index counts_[3]{};
};
