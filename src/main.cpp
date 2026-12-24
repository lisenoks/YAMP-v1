#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>

#include "Lexer.h"
#include "Parser.h"
#include "SemanticAnalyzer.h"

namespace {
int run(const std::filesystem::path& inputPath, const std::filesystem::path& outputPath) {
    std::error_code fileError;
    if (std::filesystem::equivalent(inputPath, outputPath, fileError)) {
        std::cerr << "Input and output must be different files.\n";
        return 2;
    }
    std::ifstream input(inputPath, std::ios::binary);
    if (!input) {
        std::cerr << "Cannot open the input file.\n";
        return 2;
    }

    Array<Token> tokens;
    LexemeTable lexemes;
    Diagnostics diagnostics;
    Lexer lexer(input, lexemes, diagnostics);
    Token token;
    do {
        token = lexer.next();
        tokens.push(token);
    } while (token.kind != Kind::Eof);
    if (input.bad() || !input.eof()) {
        std::cerr << "Cannot read the input file.\n";
        return 2;
    }
    input.close();

    ParseTree tree;
    Parser parser(tokens, tree, diagnostics);
    parser.parse();
    SemanticAnalyzer semantics(tokens, tree, lexemes, diagnostics);
    semantics.analyze();

    std::ofstream out(outputPath, std::ios::binary);
    if (!out) {
        std::cerr << "Cannot open the output file.\n";
        return 2;
    }

    out << "Языки и методы программирования. Вариант 1\n"
           "Позиции указаны в формате строка:столбец. Нумерация с 1.\n"
           "\n=== Хеш-таблица лексем ===\n";
    lexemes.print(out);
    out << "\n=== Последовательность токенов ===\n"
           "Позиция | Тип | Лексема | Индекс\n";
    for (Index i = 0; i < tokens.size(); ++i) {
        const Token& item = tokens[i];
        out << item.location << " | " << kindName(item.kind) << " | ";
        lexemes.write(out, item.lexeme);
        out << " | ";
        if (item.lexeme == none) {
            out << '-';
        } else {
            out << item.lexeme;
        }
        out << '\n';
    }
    out << "\n=== Дерево разбора ===\n";
    tree.print(out, tokens, lexemes);

    const Index lexical = diagnostics.count(Stage::Lexical);
    const Index syntax = diagnostics.count(Stage::Syntax);
    const Index semantic = diagnostics.count(Stage::Semantic);
    out << "\n=== Диагностика ===\n"
        << "Лексических: " << lexical << " | Синтаксических: " << syntax
        << " | Семантических: " << semantic << '\n';
    diagnostics.print(out, lexemes);

    out << "\n=== Постфиксная запись ===\n";
    if (lexical == 0 && syntax == 0) {
        if (semantic != 0) {
            out << "[Структурный перевод программы с семантическими ошибками]\n";
        }
        semantics.printPostfix(out);
    } else {
        out << "Полный перевод недоступен из-за лексических или синтаксических ошибок.\n";
    }
    out.close();
    if (!out) {
        std::cerr << "Cannot write the output file.\n";
        return 2;
    }
    return lexical == 0 && syntax == 0 && semantic == 0 ? 0 : 1;
}
}

#ifdef _WIN32
int wmain(int argc, wchar_t* argv[]) {
#else
int main(int argc, char* argv[]) {
#endif
    if (argc > 3) {
        std::cerr << "Usage: variant1 [input.txt] [output.txt]\n";
        return 2;
    }
    try {
        const auto input = argc >= 2 ? std::filesystem::path(argv[1]) : "input.txt";
        const auto output = argc >= 3 ? std::filesystem::path(argv[2]) : "output.txt";
        return run(input, output);
    } catch (const std::exception& error) {
        std::cerr << "Analyzer failed: " << error.what() << '\n';
        return 2;
    }
}
