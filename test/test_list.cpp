#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <stdexcept>
#include "List.h" 


// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (без <initializer_list>)


// Создает список из std::vector
template <typename T>
List<T> createList(const std::vector<T>& elements) {
    List<T> list;
    typename List<T>::Iterator tail = list.end();
    bool isFirst = true;
    for (const auto& val : elements) {
        if (isFirst) {
            list.insert_front(val);
            tail = list.begin();
            isFirst = false;
        }
        else {
            list.insert(tail.getNode(), val);
            ++tail;
        }
    }
    return list;
}

// Преобразует список в вектор для удобного сравнения
template <typename T>
std::vector<T> listToVector(const List<T>& list) {
    std::vector<T> result;
    for (const auto& val : list) {
        result.push_back(val);
    }
    return result;
}


// 1. БАЗОВЫЕ ТЕСТЫ


TEST(ListBasicTest, DefaultConstructor) {
    List<int> lst;
    EXPECT_EQ(lst.begin(), lst.end()); // Список пуст
}

TEST(ListBasicTest, ParametrizedConstructor) {
    List<int> lst(4, 7); // 4 элемента со значением 7
    std::vector<int> expected = { 7, 7, 7, 7 };
    EXPECT_EQ(listToVector(lst), expected);
}

TEST(ListBasicTest, InsertAndEraseFront) {
    List<int> lst = createList<int>({ 10, 20, 30 });
    std::vector<int> expected_before = { 10, 20, 30 };
    EXPECT_EQ(listToVector(lst), expected_before);

    lst.erase_front();
    std::vector<int> expected_after = { 20, 30 };
    EXPECT_EQ(listToVector(lst), expected_after);
}

TEST(ListBasicTest, InsertAndEraseMiddle) {
    List<int> lst = createList<int>({ 1, 2, 3 });

    // Вставляем 99 после первого элемента 
    auto it = lst.begin();
    lst.insert(it.getNode(), 99);
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 1, 99, 2, 3 }));

    // Удаляем 99 
    lst.erase(it.getNode());
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 1, 2, 3 }));
}


// 2. ТЕСТЫ ОПЕРАТОРА [] И ИСКЛЮЧЕНИЙ


TEST(ListIndexTest, ReadAndWrite) {
    List<int> lst = createList<int>({ 10, 20, 30 });

    EXPECT_EQ(lst[0], 10);
    lst[1] = 99; // Проверка записи
    EXPECT_EQ(listToVector(lst), std::vector<int>({ 10, 99, 30 }));
}

TEST(ListIndexTest, OutOfBoundsThrows) {
    List<int> lst = createList<int>({ 1, 2 });

    // Проверка, что бросается правильное исключение
    EXPECT_THROW(lst[5], std::out_of_range);
    EXPECT_THROW(lst[2], std::out_of_range);
}


// 3. ТЕСТЫ ПРАВИЛА ТРЕХ (Копирование и Присваивание)


TEST(ListRuleOfThreeTest, CopyConstructorDeepCopy) {
    List<int> original = createList<int>({ 1, 2, 3 });
    List<int> copy = original; // Конструктор копирования

    copy[0] = 99; // Меняем копию
    EXPECT_EQ(original[0], 1); // Оригинал не изменился
    EXPECT_EQ(copy[0], 99);
}

TEST(ListRuleOfThreeTest, AssignmentOperatorDeepCopy) {
    List<int> original = createList<int>({ 1, 2, 3 });
    List<int> assigned;
    assigned = original; // Оператор присваивания

    assigned[1] = 99;
    EXPECT_EQ(original[1], 2);
    EXPECT_EQ(assigned[1], 99);
}


// 4. ПАРАМЕТРИЗОВАННЫЙ ТЕСТ ДЛЯ ЗАДАЧИ 9 (reverse)


class ListReverseTest : public ::testing::TestWithParam<std::vector<int>> {};

TEST_P(ListReverseTest, ReverseArray) {
    std::vector<int> input = GetParam();

    List<int> lst = createList(input);
    lst.reverse();

    std::vector<int> expected(input.rbegin(), input.rend());
    EXPECT_EQ(listToVector(lst), expected);
}

INSTANTIATE_TEST_SUITE_P(
    ReverseCases,
    ListReverseTest,
    ::testing::Values(
        std::vector<int>{},     
        std::vector<int>{1},                
        std::vector<int>{1, 2},          
        std::vector<int>{1, 2, 3},         
        std::vector<int>{5, 4, 3, 2, 1},
        std::vector<int>{-1, 0, 1}           
    )
);


// 5. ТЕСТЫ НА КРАЙНИЕ СЛУЧАИ И БЕЗОПАСНОСТЬ (NULLPTR)


TEST(ListEdgeCasesTest, NullPointersSafety) {
    List<int> lst;

    // 1. Проверка insert с nullptr
    EXPECT_EQ(lst.insert(nullptr, 10), nullptr);

    // 2. Проверка erase с nullptr
    EXPECT_EQ(lst.erase(nullptr), nullptr);

    // 3. Проверка erase, когда после узла ничего нет
    lst.insert_front(5);
    auto it = lst.begin();
    EXPECT_EQ(lst.erase(it.getNode()), nullptr);

    // 4. Удаление из пустого списка
    List<int> emptyList;
    EXPECT_EQ(emptyList.erase_front(), nullptr);
}


// 6. ТЕСТЫ КОНСТАНТНОСТИ (const)


TEST(ListConstCorrectnessTest, ConstListAccess) {
    List<int> normalList = createList<int>({ 10, 20, 30 });

    // Приводим к константной ссылке
    const List<int>& constList = normalList;

    // Проверяем чтение через const версию operator[]
    EXPECT_EQ(constList[0], 10);
    EXPECT_EQ(constList[2], 30);

    // Проверяем работу const версии итераторов
    std::vector<int> result;
    for (auto it = constList.begin(); it != constList.end(); ++it) {
        result.push_back(*it);
    }
    EXPECT_EQ(result, std::vector<int>({ 10, 20, 30 }));
}


// 7. ТЕСТ ШАБЛОННОСТИ (Проверка работы не только с int)


TEST(ListTemplateTest, WorksWithStrings) {
    List<std::string> strList;
    strList.insert_front("World");
    strList.insert_front("Hello");

    EXPECT_EQ(strList[0], "Hello");
    EXPECT_EQ(strList[1], "World");

    strList.reverse(); // Проверяем инверсию строк

    EXPECT_EQ(strList[0], "World");
    EXPECT_EQ(strList[1], "Hello");
}