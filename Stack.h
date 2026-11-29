#pragma once

#include <iostream>
#include <vector>
#include <stdexcept>
#include <utility>
#include <locale.h>
#include <string>


template <typename T>
class Stack {
	std::vector<T> data;
public:
	bool isEmpty() const {
		return data.empty();
	}
	void push(const T& val) {
		data.push_back(val);
	}
	void pop() {
		if (isEmpty()) throw std::out_of_range("Pop from emty stack");
		data.pop_back();
	}
	T& top() {
		if (isEmpty()) throw std::out_of_range("Top from empty stask");
		return data.back();
	}
	const T& top() const {
		if (isEmpty()) throw std::out_of_range("Top from empty stask");
		return data.back();
	}
	size_t size() const {
		return data.size();
	}
	void swap(Stack& other) noexcept {
		data.swap(other.data);
	}
	bool operator==(const Stack& other) const { return data == other.data; }
	bool operator!=(const Stack& other) const { return !(*this == other); }
	bool operator<(const Stack& other) const { return data < other.data; }
	bool operator>(const Stack& other) const { return data > other.data; }
};

template <typename T>
class Queue {
	std::vector<T> data; //фикс массив
	size_t head, tail; // индекс начала и конца
	size_t count; //текущее количество элементов
	size_t max_size; // max вместимость
public:
	explicit Queue(size_t n) : data(n), head(0), tail(0), count(0), max_size(n) {};
	bool isEmpty() const { return count == 0; };
	bool isFull() const { return count == max_size; };
	size_t size() const { return count; };

	void push(const T& val) {
		if (isFull()) {
			size_t new_size = (max_size == 0) ? 1 : max_size * 2;
			std::vector<T> new_data(new_size);

			for (size_t i = 0; i < count; ++i)
				new_data[i] = data[(head + i) % max_size];

			data.swap(new_data);  
			max_size = new_size;
			head = 0;
			tail = count % new_size;
		}
		data[tail] = val;
		tail = (tail + 1) % max_size; // двигаем конец(хвост) по кругу
		count++;
	}
	void pop() {
		if (isEmpty()) throw std::out_of_range("Queue is empty");
		head = (head + 1) % max_size; // двигаем начало(голову) по кругу
		count--;
	}
	T& first() {
		if (isEmpty()) throw std::out_of_range("Queue is empty");
		return data[head];
	}
	T& last() {
		if (isEmpty()) throw std::out_of_range("Queue is empty");
		if (tail == 0) return data[max_size - 1];
		return data[tail - 1];
	}
	void swap(Queue& other) noexcept {
		data.swap(other.data);
		std::swap(head, other.head);
		std::swap(tail, other.tail);
		std::swap(count, other.count);
		std::swap(max_size, other.max_size);
	}
	bool operator==(const Queue& other) const {
		if (count != other.count) return false; 
		for (size_t i = 0; i < count; i++) {
			size_t x1 = (head + i) % max_size;
			size_t x2 = (other.head + i) % other.max_size;
			if (data[x1] != other.data[x2]) {
				return false; 
			}
		}
		return true; 
	}
	bool operator!=(const Queue& other) const {
		return !(*this == other);
	}
	bool operator<(const Queue& other) const {
		size_t min_count = (count < other.count) ? count : other.count;
		for (size_t i = 0; i < min_count; ++i) {
			size_t x1 = (head + i) % max_size;
			size_t x2 = (other.head + i) % other.max_size;
			if (data[x1] < other.data[x2]) return true;  
			if (data[x1] > other.data[x2]) return false; 
		}
		// Если все общие элементы равны, то меньше та, которая короче
		return count < other.count;
	}
	bool operator>(const Queue& other) const { return other < *this; }
};

// ЗАДАЧА 1
struct Result {
	bool V; // Валидна ли строка
	int min; // минимальное число исправлений
};

inline bool pair_check(char open, char close) {
	return (open == '(' && close == ')') ||
		(open == '[' && close == ']') ||
		(open == '{' && close == '}');
}

inline Result check_fix(const std::string& s) {
	Stack<char> r;
	int fullpair = 0; // полные пары
	int allbracket = 0; // все скобки

	for (size_t i = 0; i < s.length(); i++) {
		char c = s[i]; // текущий символ
		if (c == '(' || c == '[' || c == '{') {
			r.push(c);
			allbracket++;
		}
		else if (c == ')' || c == ']' || c == '}') {
			allbracket++;
			while (!r.isEmpty()) {// ищем пару пока стек не пуст
				if (pair_check(r.top(), c)) {
					r.pop(); // нашли пару 
					fullpair++;
					break;
				}
				else r.pop(); // удаляем мешающуюся скобку
			}
		}
	}
	int cnt = allbracket - (2 * fullpair);
	return { cnt == 0, cnt };
}



