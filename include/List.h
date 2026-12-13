#pragma once
#include <stdexcept>
#include <iostream>

template <typename T>
class List {
private:
	struct Node {
		T data = T{};
		Node* next = nullptr;
		Node(const T& value, Node* next_ptr = nullptr) : data(value), next(next_ptr) {}
	};
	Node* first = nullptr;

public:
	List():first(nullptr){}
	List(int n, T value = T()) {
		if (n == 0) return;
		Node* cur = new Node(value, nullptr);
		first = cur;
		for (int i = 1; i < n; i++) {
			Node* tmp = new Node(value, nullptr);
			cur->next = tmp;
			cur = cur->next;
		}
	}
	~List() {
		Node* cur = first;
		while (cur) {
			Node* next = cur->next;
			delete cur;
			cur = next;
		}
	}
	List(const List& other) {
		if (other.first == nullptr) return;
		Node* cur = other.first;
		Node* tmp = new Node(cur->data, nullptr);
		first = tmp;
		cur = cur->next;
		while (cur) {
			Node* tmp2 = new Node(cur->data);
			tmp->next = tmp2;
			tmp = tmp2;
			cur = cur->next;
		}
	}
	List& operator=(const List& other) {
		if (this == &other) return *this;
		Node* cur = first;
		while (cur) {
			Node* next = cur->next;
			delete cur;
			cur = next;
		}
		first = nullptr;
		if (other.first != nullptr) {
			Node* cur_other = other.first;
			Node* tmp = new Node(cur_other->data, nullptr);
			first = tmp;
			cur_other = cur_other->next;
			while (cur_other) {
				Node* tmp2 = new Node(cur_other->data);
				tmp->next = tmp2;
				tmp = tmp2;
				cur_other = cur_other->next;
			}
		}
		return *this;
	}
	Node* insert(Node* prev, const T& value) {
		if (prev == nullptr) return nullptr; 
		Node* newNode = new Node(value, prev->next);
		prev->next = newNode;
		return newNode;
	}
	Node* insert_front(const T& value) {
		first = new Node(value, first);
		return first; 
	}
	Node* erase(Node* prev) {
		if (prev == nullptr || prev->next == nullptr) return nullptr;
		Node* save = prev->next;
		prev->next = save->next;
		delete save;
		return prev->next;
	}
	Node* erase_front() {
		if (first == nullptr) return nullptr;
		Node* save = first;
		first = first->next;
		delete save;
		return first;   
	}

	void print() const {
		Node* curr = first;
		while (curr != nullptr) {
			std::cout << curr->data;
			if (curr->next != nullptr) std::cout << " -> ";
			curr = curr->next;
		}
		std::cout << " -> nullptr\n";
	}

	class Iterator {
	private:
		Node* current;
	public:
		Iterator(Node* node) : current(node) {}
		// Оператор разыменования (*it)
		T& operator*() { return current->data; }
		const T& operator*() const { return current->data; }
		// Префикс (++it)
		Iterator& operator++() {
			if (current) current = current->next;
			return *this;
		}
		// Постфикс (it++)
		Iterator operator++(int) {
			Iterator temp = *this;
			if (current) current = current->next;
			return temp;
		}
		bool operator==(const Iterator& other) const { return current == other.current; }
		bool operator!=(const Iterator& other) const { return current != other.current; }
		// Получить указатель на узел
		Node* getNode() const { return current; }
	};
	Iterator begin() { return Iterator(first); }
	Iterator end() { return Iterator(nullptr); }
	Iterator begin() const { return Iterator(first); }
	Iterator end() const { return Iterator(nullptr); }

	T& operator[](size_t index) {
		Node* cur = first;
		size_t count = 0;
		while (cur != nullptr && count < index) {
			cur = cur->next;
			count++;
		}
		if (cur == nullptr) {
			throw std::out_of_range("Index out of range");
		}
		return cur->data;
	}

	// Константная версия оператора []
	const T& operator[](size_t index) const {
		Node* cur = first;
		size_t count = 0;
		while (cur != nullptr && count < index) {
			cur = cur->next;
			count++;
		}
		if (cur == nullptr) {
			throw std::out_of_range("Index out of range");
		}
		return cur->data;
	}

	//ЗАДАЧА 9 "ИНВЕРТИРОВАТЬ СПИСОК ЗА ОДИН ПРОХОД"
	void reverse() {
		Node* prev = nullptr;
		Node* cur = first;
		Node* nextN = nullptr;
		while (cur != nullptr) {
			nextN = cur->next;
			cur->next = prev;
			prev = cur;
			cur = nextN;
		}
		first = prev;
	}
};