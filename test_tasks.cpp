#define _SILENCE_TR1_NAMESPACE_DEPRECATION_WARNING
#define GTEST_HAS_TR1_TUPLE 0

#include "gtest.h"
#include "Stack.h"


// ТЕСТЫ ДЛЯ СТЕКА

TEST(StackTest, IsInitiallyEmpty) {// создание
    Stack<int> s;
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(0, s.size());
}

TEST(StackTest, PushAndPop) {
    Stack<int> s;
    s.push(10);
    s.push(20);
    EXPECT_FALSE(s.isEmpty());
    EXPECT_EQ(2, s.size());
    EXPECT_EQ(20, s.top()); 

    s.pop();
    EXPECT_EQ(10, s.top());
    EXPECT_EQ(1, s.size());
}

TEST(StackTest, ThrowsOnEmptyPopAndTop) {
    Stack<int> s;
    EXPECT_THROW(s.pop(), std::out_of_range);
    EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackTest, ComparisonOperators) {
    Stack<int> s1, s2;
    s1.push(1); s1.push(2);
    s2.push(1); s2.push(2);

    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 != s2);

    s2.pop();
    EXPECT_FALSE(s1 == s2);
    EXPECT_TRUE(s1 > s2); // s1 длиннее
}

TEST(StackTest, BecomesEmptyAfterPoppingAll) {// очистка до нуля
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);
    EXPECT_EQ(3, s.size());

    // Вынимаем все элементы
    s.pop();
    s.pop();
    s.pop();

    // Проверяем, что стек снова абсолютно пуст
    EXPECT_TRUE(s.isEmpty());
    EXPECT_EQ(0, s.size());
}


// ТЕСТЫ ДЛЯ ОЧЕРЕДИ

TEST(QueueTest, IsInitiallyEmpty) {
    Queue<int> q(5);
    EXPECT_TRUE(q.isEmpty());
    EXPECT_FALSE(q.isFull());
    EXPECT_EQ(0, q.size());
}

TEST(QueueTest, PushAndPop_FIFO) {
    Queue<int> q(3);
    q.push(1);
    q.push(2);
    EXPECT_EQ(1, q.first()); 
    EXPECT_EQ(2, q.last());  

    q.pop();
    EXPECT_EQ(2, q.first());
    EXPECT_EQ(1, q.size());
}

TEST(QueueTest, CircularBufferLogic) {
    Queue<int> q(3);
    q.push(1); q.push(2); q.push(3);
    EXPECT_TRUE(q.isFull());

    q.pop(); // Удаляем 1
    q.push(4); // Добавляем 4 (должен встать на место 1)

    EXPECT_EQ(2, q.first());
    EXPECT_EQ(4, q.last());
}

TEST(QueueTest, GrowsWhenFull) {
    Queue<int> q(2);
    q.push(1);
    q.push(2);
    EXPECT_TRUE(q.isFull());

    // Раньше здесь был throw, теперь — авторасширение
    EXPECT_NO_THROW(q.push(3));

    // Данные не потерялись, порядок сохранён
    EXPECT_EQ(3, q.size());
    EXPECT_FALSE(q.isFull());       // ёмкость стала 4

    EXPECT_EQ(1, q.first());
    EXPECT_EQ(3, q.last());

    q.pop();
    EXPECT_EQ(2, q.first());
    EXPECT_EQ(3, q.last());
}

TEST(QueueTest, ThrowsOnEmptyPop) {
    Queue<int> q(5);
    EXPECT_THROW(q.pop(), std::out_of_range);
    EXPECT_THROW(q.first(), std::out_of_range);
    EXPECT_THROW(q.last(), std::out_of_range);
}

TEST(QueueTest, BecomesEmptyAfterPoppingAllAndRefill) {// очистка плюс повторное заполнение
    Queue<int> q(3);
    q.push(10);
    q.push(20);
    q.push(30);

    // Очищаем до конца
    q.pop();
    q.pop();
    q.pop();

    // Проверяем, что она пуста
    EXPECT_TRUE(q.isEmpty());
    EXPECT_FALSE(q.isFull());
    EXPECT_EQ(0, q.size());

    // А теперь проверяем, что мы можем снова её заполнить
    q.push(40);
    q.push(50);
    q.push(60);

    EXPECT_TRUE(q.isFull()); // Снова заполнилась
    EXPECT_EQ(40, q.first()); // Первый элемент теперь 40
    EXPECT_EQ(60, q.last());  // Последний элемент теперь 60
}


// ТЕСТЫ ДЛЯ ФУНКЦИИ CHECK_FIX (Задача 1)


TEST(BracketsTest, ValidSequences) {
    EXPECT_TRUE(check_fix("").V);        // Пустая строка
    EXPECT_TRUE(check_fix("()").V);      // Простые
    EXPECT_TRUE(check_fix("[]{}").V);    // Разные типы
    EXPECT_TRUE(check_fix("([]{})").V);  // Вложенные

    EXPECT_EQ(0, check_fix("(){}").min);
}

TEST(BracketsTest, InvalidSequences_MissingClosing) {
    Result r1 = check_fix("(");
    EXPECT_FALSE(r1.V);
    EXPECT_EQ(1, r1.min); // Не хватает одной закрывающей

    Result r2 = check_fix("([");
    EXPECT_FALSE(r2.V);
    EXPECT_EQ(2, r2.min); // Не хватает двух закрывающих
}

TEST(BracketsTest, InvalidSequences_MissingOpening) {
    Result r1 = check_fix(")");
    EXPECT_FALSE(r1.V);
    EXPECT_EQ(1, r1.min);

    Result r2 = check_fix("]}{");
    EXPECT_FALSE(r2.V);
    EXPECT_EQ(3, r2.min); // Надо исправить 3 скобки
}

TEST(BracketsTest, InvalidSequences_Mismatched) {
    // алгоритм удаляет неподходящие, пока не найдет нужную или стек не опустеет
    Result r1 = check_fix("(]");
    EXPECT_FALSE(r1.V);
    EXPECT_EQ(2, r1.min); // '(' удаляется, ']' остается без пары. (1+1=2)

    Result r2 = check_fix("([)]");
    EXPECT_FALSE(r2.V);
    EXPECT_EQ(2, r2.min); // '[' и ']' удаляются. Остаются '(' и ')', которые тоже не образуют пару из-за порядка
}

TEST(BracketsTest, MixedCorrectAndIncorrect) {
    Result r1 = check_fix("()(");
    EXPECT_FALSE(r1.V);
    EXPECT_EQ(1, r1.min); // Одна лишняя открывающая

    Result r2 = check_fix("())");
    EXPECT_FALSE(r2.V);
    EXPECT_EQ(1, r2.min); // Одна лишняя закрывающая
}

TEST(BracketsTest, MathEquation_Valid) {
    std::string equation = "5 * (2 + 3) - [10 / (2 * 5)] + {4 - 1}";

    Result r = check_fix(equation);

    EXPECT_TRUE(r.V);
    EXPECT_EQ(0, r.min); 
}

TEST(BracketsTest, MathEquation_MissingClosing) {
    std::string equation = "10 * (5 + 2) / (4 - 1";

    Result r = check_fix(equation);

    EXPECT_FALSE(r.V);   
    EXPECT_EQ(1, r.min); 
}

TEST(BracketsTest, MathEquation_MismatchedTypes) {
    std::string equation = "3 * [10 - (2 + 3) )";
    Result r = check_fix(equation);
    EXPECT_FALSE(r.V);
    EXPECT_EQ(2, r.min);
}