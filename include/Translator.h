#pragma once

#include "Stack.h"
#include <cmath>
#include <sstream>
#include <map>


struct Token {
    std::string text;        // прочитанный кусок
    bool isNumber = false;   // true — число, false — знак или скобка
    bool isIdent = false;    // true, если это имя переменной
    double value = 0;        // значение ("" -> double)
};

// Читает ИМЯ ПЕРЕМЕННОЙ
inline Token readIdentifier(const std::string& s, size_t start) {
    size_t j = start;
    while (j < s.size()) {
        char c = s[j];
        bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        bool isDigit = (c >= '0' && c <= '9');
        if (isLetter || isDigit || c == '_') {
            j++;
        }
        else {
            break;
        }
    }

    Token t;
    t.text = s.substr(start, j - start);
    t.isIdent = true; // - переменная
    return t;
}

// Читает ЧИСЛО, которое начинается c позиции start.
inline Token readNumber(const std::string& s, size_t start) {

    enum class St { S, Q1, Q2, Q3, Q4 };  // имена состояний КА
    St st = St::S;
    size_t j = start;
    bool go = true;                       // число продолжается

    while (go && j < s.size()) {
        char c = s[j];

        switch (st) {
        case St::S:                       // начальная позиция
            if (c >= '1' && c <= '9') { st = St::Q1; j++; }
            else if (c == '0') { st = St::Q2; j++; }
            else throw std::runtime_error("число не может начинаться с точки");
            break;

        case St::Q1:                      // целая часть
            if (c >= '0' && c <= '9') { j++; }
            else if (c == '.') { st = St::Q3; j++; }
            else go = false;              // число закончилось
            break;

        case St::Q2:                      //одиночный ноль
            if (c == '.') { st = St::Q3; j++; }
            else if (c >= '0' && c <= '9')
                throw std::runtime_error("ведущие нули запрещены");  // 0123 и тд
            else go = false;
            break;

        case St::Q3:
            if (c >= '0' && c <= '9') { st = St::Q4; j++; }
            else throw std::runtime_error("после точки должна быть цифра");
            break;

        case St::Q4:                      // дробная часть
            if (c >= '0' && c <= '9') { j++; }
            else if (c == '.') throw std::runtime_error("в числе несколько точек");
            else go = false;
            break;
        }
    }

    if (st == St::Q3)                     // строка кончилась сразу после точки
        throw std::runtime_error("число не может заканчиваться точкой");

    Token t;
    t.text = s.substr(start, j - start);  // вырезаем прочитанный кусок
    t.isNumber = true;
    std::istringstream iss(t.text);                  // создаём поток из нашей строки
    iss.imbue(std::locale::classic());               // classic() — эталонная "C" локаль, где разделитель ТОЧКА
    iss >> t.value;                                  // читаем число в double         
    //пришлось так сделать, т.к при setlocale дробное значение обрезается
    return t;
}

inline std::vector<Token> tokenize(const std::string& s) { // лексический анализ(строку в набор токенов)
    std::vector<Token> out;
    size_t i = 0;

    while (i < s.size()) {
        char c = s[i];
        if (c == ' ' || c == '\t') {
            i++;
            continue;
        }

        if ((c >= '0' && c <= '9') || c == '.') {
            Token t = readNumber(s, i);
            out.push_back(t);
            i += t.text.size();           // перепрыгнули через число
            continue;
        }

        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_') {// переменная
            Token t = readIdentifier(s, i);
            out.push_back(t);
            i += t.text.size();
            continue;
        }

        if (c == '*' && i + 1 < s.size() && s[i + 1] == '*') {//возведение в степень
            Token t;
            t.text = "**";
            t.isNumber = false;
            out.push_back(t);
            i += 2;                 // перепрыгнули через обе звёздочки
            continue;
        }

        // если не число то это знак или скобка
        if (c != '+' && c != '-' && c != '*' && c != '/' && c != '^' && c != '(' && c != ')' && c != '=')
            throw std::runtime_error("недопустимый символ");

        Token t;
        t.text = std::string(1, c);       // строка из одного символа
        t.isNumber = false;               // это не число
        out.push_back(t);
        i++;
    }
    return out;
}

// синтаксический анализ
inline void checkSyntax(std::vector<Token>& tokens) {
    if (tokens.empty()) return;
    enum class State {
        EXPECT_NUMBER, // ожидаем число или скобку
        EXPECT_OPERATOR // ожидаем знак
    };

    State st = State::EXPECT_NUMBER;
    Stack<char> brackets; // стэк скобок
    const Token* prev = nullptr; //предыдущий элемент

    for (Token& t : tokens) {
        if (st == State::EXPECT_NUMBER) {
            if (t.isNumber || t.isIdent) {
                st = State::EXPECT_OPERATOR;
            }
            else if (t.text == "(") {
                brackets.push('(');
            }
            else if (t.text == "+" || t.text == "-") {//унарные операции
                if (prev != nullptr && (prev->isNumber || prev->text == ")"))
                    throw std::runtime_error("оператор '" + t.text + "' в неподходящем месте");
                t.text = "u" + t.text;// меняем текст токена на u(-+) - унарный
                st = State::EXPECT_NUMBER;
            }
            else {
                throw std::runtime_error("ожидалось число или '(', а найдено '" + t.text + "'");
            }
        }
        else {//ждем знак
            if (t.isNumber || t.isIdent || t.text == "(") {
                throw std::runtime_error("ожидался оператор, а найдено '" + t.text + "'");
            }
            else if (t.text == ")") {
                if (brackets.isEmpty()) {
                    throw std::runtime_error("лишняя ')'");
                }
                brackets.pop(); // Снимаем скобку со стека (пара найдена)
            }
            else {
                st = State::EXPECT_NUMBER;
            }
        }
        prev = &t;
    }

    if (st == State::EXPECT_NUMBER) {
        throw std::runtime_error("выражение оборвано: не хватает числа в конце");
    }

    if (!brackets.isEmpty()) {
        throw std::runtime_error("не закрыта '('");
    }
}

// приоритет оператора
inline int priority(const std::string& op) {
    if (op == "+" || op == "-")        return 1;
    if (op == "*" || op == "/")        return 2;
    if (op == "^" || op == "**")       return 4;
    if (op == "u+" || op == "u-")      return 3;
    return 0;
}

// Является ли оператор правоассоциативным(то-есть справа налево, а не слева направо)
inline bool isRightAssoc(const std::string& op) {
    return op == "^" || op == "**" || op == "u+" || op == "u-";
}

// ИНФИКС В ПОСТФИКС
inline std::vector<Token> toPostfix(const std::vector<Token>& p) {
    std::vector<Token> out;       //ответ
    Stack<std::string> st;        //текст оператора

    for (const Token& t : p) {
        if (t.isNumber || t.isIdent) {
            out.push_back(t);
        }
        else if (t.text == "(") {
            st.push("(");
        }
        else if (t.text == ")") {//выталкиваем всё до ")"
            while (!st.isEmpty() && st.top() != "(") {
                Token op;
                op.text = st.top();
                out.push_back(op);
                st.pop();
            }
            if (!st.isEmpty()) st.pop();        // убираем '('
        }
        else {
            // Выталкиваем из стека равные или которые сильнее. Для правоассоциативных равные не выталкиваем.
            while (!st.isEmpty()) {
                const std::string& top = st.top();
                if (top == "(") break;

                int pTop = priority(top);//последний в стэке
                int pCur = priority(t.text);//текущий

                if (pTop > pCur) {
                    out.push_back(Token{ top, false, 0 });
                    st.pop();
                }
                else if (pTop == pCur && !isRightAssoc(t.text)) {
                    out.push_back(Token{ top, false, 0 });
                    st.pop();
                }
                else break;
            }
            st.push(t.text);
        }
    }

    //остаток стека в ответ
    while (!st.isEmpty()) {
        out.push_back(Token{ st.top(), false, 0 });
        st.pop();
    }

    return out;
}


//Вычисление по постфиксной записи
inline double Calculate(const std::vector<Token>& postfix, const std::map<std::string, double>& vars) {
    Stack<double> st;
    for (const Token& t : postfix) {
        if (t.isNumber) {
            st.push(t.value);
        }
        else if (t.isIdent) {
            auto it = vars.find(t.text);
            if (it == vars.end())
                throw std::runtime_error("неизвестная переменная: " + t.text);
            st.push(it->second);
        }
        else {
            if (t.text == "u-" || t.text == "u+") {
                if (st.isEmpty()) throw std::runtime_error("не хватает операнда для " + t.text);

                double val = st.top();
                st.pop();

                if (t.text == "u-") st.push(-val);
                else st.push(val);
            }
            else {
                if (st.size() < 2) throw std::runtime_error("не хватает операндов для " + t.text);

                double right = st.top(); st.pop();
                double left = st.top(); st.pop();

                if (t.text == "+") st.push(left + right);
                else if (t.text == "-") st.push(left - right);
                else if (t.text == "*") st.push(left * right);
                else if (t.text == "/") {
                    if (right == 0.0) throw std::runtime_error("деление на ноль");
                    st.push(left / right);
                }
                else if (t.text == "^" || t.text == "**") {
                    st.push(std::pow(left, right));
                }
            }
        }
    }

    if (st.size() != 1) throw std::runtime_error("ошибка в выражении: лишние числа или операторы");
    return st.top(); // В стеке должен остаться ровно один элемент
}