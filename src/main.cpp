#include <iostream>
#include <sstream>
#include <string>
#include "List.h" 
//#include <locale.h>

int main() {
    //setlocale(LC_ALL, "RU");
    std::string line;

    while (true) {
        // Создаем НОВЫЙ список на каждой итерации. 
        List<int> myList;

        std::cout << "\nВведите числа через пробел (или 'q' для выхода): ";
        std::getline(std::cin, line);

        // Условие выхода из программы
        if (line == "q" || line == "Q" || line.empty()) {
            std::cout << "Выход из программы.\n";
            break;
        }

        std::stringstream ss(line);
        int val;
        List<int>::Iterator tail = myList.end();
        bool isFirst = true;

        // Читаем числа и вставляем в конец
        while (ss >> val) {
            if (isFirst) {
                myList.insert_front(val);
                tail = myList.begin();
                isFirst = false;
            }
            else {
                myList.insert(tail.getNode(), val);
                ++tail;
            }
        }

        std::cout << "Исходный список:       ";
        myList.print();

        // Выполняем Задачу 9
        myList.reverse();

        std::cout << "Инвертированный список: ";
        myList.print();
    }

    return 0;
}