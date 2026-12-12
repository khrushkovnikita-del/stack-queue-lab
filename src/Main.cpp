#include <iostream>
#include <string>
#include "Translator.h"
#include <locale.h>

int main() {
    setlocale(LC_ALL, "");
    std::string line;
    std::map<std::string, double> variables;
    variables["PI"] = 3.14159265358979323846;
    variables["E"] = 2.71828182845904523536;

    while (true) {
        std::cout << ">>> ";

        // Читаем строку. Если Ctrl+D/Ctrl+Z — выходим.
        if (!std::getline(std::cin, line)) break;

        if (line.empty()) continue;

        // Команды выхода
        if (line == "exit" || line == "quit") break;

        try {
            auto tokens = tokenize(line);
            if (tokens.empty()) continue;

            // Ищем присваивание: [переменная] [=] [переменная] [=] ... [выражение]
            std::vector<std::string> varsToAssign;
            size_t i = 0;

            // Пока видим "переменная =" — запоминаем имя и шагаем дальше
            while (i + 1 < tokens.size() && tokens[i].isIdent && tokens[i + 1].text == "=") {
                varsToAssign.push_back(tokens[i].text);
                i += 2;
            }

            if (!varsToAssign.empty()) {
                // Проверка, что мы не пытаемся перезаписать константу
                for (const auto& var : varsToAssign) {
                    if (var == "PI" || var == "E") {
                        throw std::runtime_error("cannot overwrite constant " + var);
                    }
                }

                // Всё, что осталось — это правая часть (выражение)
                std::vector<Token> exprTokens(tokens.begin() + i, tokens.end());
                if (exprTokens.empty()) throw std::runtime_error("empty right side of '='");

                for (const auto& t : exprTokens) {
                    if (t.text == "=") {
                        throw std::runtime_error("left side of '=' must be a variable, not an expression");
                    }
                }

                checkSyntax(exprTokens);
                double result = Calculate(toPostfix(exprTokens), variables);

                // Присваиваем результат всем, кого собрали
                for (const auto& var : varsToAssign) variables[var] = result;
            }
            else {//выражение
                checkSyntax(tokens);
                auto postfix = toPostfix(tokens);
                double result = Calculate(postfix, variables);

                std::cout << result << "\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
