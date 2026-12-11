#include <gtest/gtest.h>
#include "Translator.h"
#include <map>
#include <string>
#include <vector>

// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ТЕСТОВ

// Превращает вектор токенов (постфикс) обратно в строку для удобного сравнения
std::string postfixToString(const std::vector<Token>& postfix) {
    std::string res;
    for (const auto& t : postfix) {
        if (!res.empty()) res += " ";
        res += t.text;
    }
    return res;
}

// 1. ТЕСТЫ ЛЕКСЕРА (ЧТЕНИЕ ЧИСЕЛ И ТОКЕНОВ)

// Параметризованный тест для проверки правильных чисел
class ValidNumberTest : public ::testing::TestWithParam<std::string> {};

TEST_P(ValidNumberTest, ParsesCorrectly) {
    auto tokens = tokenize(GetParam());
    ASSERT_EQ(tokens.size(), 1);
    EXPECT_TRUE(tokens[0].isNumber);
}
INSTANTIATE_TEST_SUITE_P(
    Numbers, ValidNumberTest,
    ::testing::Values("0", "1", "123", "1.34", "0.5", "100.001")
);

// Параметризованный тест для проверки НЕПРАВИЛЬНЫХ чисел (должны кидать исключение)
class InvalidNumberTest : public ::testing::TestWithParam<std::string> {};

TEST_P(InvalidNumberTest, ThrowsException) {
    EXPECT_THROW(tokenize(GetParam()), std::runtime_error);
}
INSTANTIATE_TEST_SUITE_P(
    BadNumbers, InvalidNumberTest,
    ::testing::Values("0123", "1.", ".0", "1.0.0", "00.5")
);

// Тест на недопустимые символы
TEST(LexerTest, CatchesInvalidCharacters) {
    EXPECT_THROW(tokenize("1ю0"), std::runtime_error);
    EXPECT_THROW(tokenize("2 + #"), std::runtime_error);
}

// Тест на склейку двойных операторов
TEST(LexerTest, HandlesDoubleStar) {
    auto tokens = tokenize("2 ** 3");
    ASSERT_EQ(tokens.size(), 3);
    EXPECT_EQ(tokens[1].text, "**");
}

// 2. ТЕСТЫ ПАРСЕРА (СИНТАКСИЧЕСКИЙ АНАЛИЗ)

// Параметризованный тест для проверки ПРАВИЛЬНЫХ выражений
class ValidExpressionTest : public ::testing::TestWithParam<std::string> {};

TEST_P(ValidExpressionTest, PassesSyntaxCheck) {
    auto tokens = tokenize(GetParam());
    EXPECT_NO_THROW(checkSyntax(tokens));
}
INSTANTIATE_TEST_SUITE_P(
    ValidSyntax, ValidExpressionTest,
    ::testing::Values(
        "2+3", "(2+3)*4", "-5+3", "2 + (3 * 4)", "a+b*c", "-(2+3)", "+ 5"
    )
);

// Параметризованный тест для проверки ОШИБОК синтаксиса
class InvalidExpressionTest : public ::testing::TestWithParam<std::string> {};

TEST_P(InvalidExpressionTest, ThrowsOnBadSyntax) {
    auto tokens = tokenize(GetParam());
    EXPECT_THROW(checkSyntax(tokens), std::runtime_error);
}
INSTANTIATE_TEST_SUITE_P(
    BadSyntax, InvalidExpressionTest,
    ::testing::Values(
        "2 + * 3", 
        "2 2",  
        "(2+3",  
        "2+3)",     
        "2 +",      
        "()",
        "2 * / 3"   
    )
);

// 3. ТЕСТЫ ПОСТФИКСНОЙ ЗАПИСИ (СОРТИРОВОЧНАЯ СТАНЦИЯ)

// Создаем структуру для параметров: входная строка -> ожидаемый постфикс
struct PostfixTestParam {
    std::string infix;
    std::string expectedPostfix;
};

class PostfixTest : public ::testing::TestWithParam<PostfixTestParam> {};

TEST_P(PostfixTest, ConvertsCorrectly) {
    auto param = GetParam();
    auto tokens = tokenize(param.infix);
    checkSyntax(tokens); // Парсер меняет u- и u+ внутри токенов
    auto postfix = toPostfix(tokens);
    EXPECT_EQ(postfixToString(postfix), param.expectedPostfix);
}

INSTANTIATE_TEST_SUITE_P(
    PostfixCases, PostfixTest,
    ::testing::Values(
        PostfixTestParam{ "2+3*4", "2 3 4 * +" },
        PostfixTestParam{ "(2+3)*4", "2 3 + 4 *" },
        PostfixTestParam{ "2^3^2", "2 3 2 ^ ^" },         // Правоассоциативность
        PostfixTestParam{ "5 - -3", "5 3 u- -" },         // Унарный минус
        PostfixTestParam{ "-2^2", "2 2 ^ u-" },           // Приоритет степени над унарным минусом
        PostfixTestParam{ "1.34+(2+4.56*(3-3))", "1.34 2 4.56 3 3 - * + +" }
    )
);

// 4. ТЕСТЫ ВЫЧИСЛЕНИЙ

struct CalcTestParam {
    std::string expr;
    double expected;
};

class CalcTest : public ::testing::TestWithParam<CalcTestParam> {};

TEST_P(CalcTest, ComputesCorrectly) {
    auto param = GetParam();
    auto tokens = tokenize(param.expr);
    checkSyntax(tokens);
    std::map<std::string, double> emptyVars;
    double result = Calculate(toPostfix(tokens), emptyVars);
    EXPECT_DOUBLE_EQ(result, param.expected);
}

INSTANTIATE_TEST_SUITE_P(
    MathExpressions, CalcTest,
    ::testing::Values(
        CalcTestParam{ "2+3", 5.0 },
        CalcTestParam{ "2+3*4", 14.0 },
        CalcTestParam{ "(2+3)*4", 20.0 },
        CalcTestParam{ "1.2+3.4", 4.6 },
        CalcTestParam{ "2^3^2", 512.0 },
        CalcTestParam{ "-2^2", -4.0 },
        CalcTestParam{ "5 - -3", 8.0 },
        CalcTestParam{ "10 / 4", 2.5 },
        CalcTestParam{ "1.34+(2+4.56*(3-3))", 3.34 }
    )
);

// Тест на переменные (имитируем то, что делает main.cpp)
TEST(CalcTest, HandlesVariablesAndConstants) {
    std::map<std::string, double> vars = { {"a", 2.0}, {"b", 3.0}, {"PI", 3.14159} };

    auto tokens = tokenize("a + b * PI");
    checkSyntax(tokens);
    double result = Calculate(toPostfix(tokens), vars);

    EXPECT_NEAR(result, 2.0 + 3.0 * 3.14159, 1e-5);
}

// Тест на неизвестную переменную
TEST(CalcTest, ThrowsOnUnknownVariable) {
    std::map<std::string, double> emptyVars;
    auto tokens = tokenize("x + 2");
    checkSyntax(tokens);
    EXPECT_THROW(Calculate(toPostfix(tokens), emptyVars), std::runtime_error);
}

// Тест на деление на ноль
TEST(CalcTest, ThrowsOnDivisionByZero) {
    std::map<std::string, double> emptyVars;
    auto tokens = tokenize("5 / (3 - 3)");
    checkSyntax(tokens);
    EXPECT_THROW(Calculate(toPostfix(tokens), emptyVars), std::runtime_error);
}


// 6. ДОПОЛНИТЕЛЬНЫЕ ТЕСТЫ ЛЕКСЕРА И ПАРСЕРА

TEST(LexerTest, HandlesComplexIdentifiers) {
    auto tokens = tokenize("x1 + my_var + _test");
    ASSERT_EQ(tokens.size(), 5);
    EXPECT_TRUE(tokens[0].isIdent);
    EXPECT_EQ(tokens[0].text, "x1");
    EXPECT_EQ(tokens[2].text, "my_var");
    EXPECT_EQ(tokens[4].text, "_test");
}

TEST(CalcTest, HandlesUnaryPlus) {
    auto tokens = tokenize("+5 + +3");
    checkSyntax(tokens);
    std::map<std::string, double> vars;
    EXPECT_DOUBLE_EQ(Calculate(toPostfix(tokens), vars), 8.0);
}

TEST(ParserTest, HandlesEmptyInputGracefully) {
    auto tokens = tokenize("    ");
    EXPECT_TRUE(tokens.empty());
    EXPECT_NO_THROW(checkSyntax(tokens));
}