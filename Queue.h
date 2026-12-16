#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class Queue {
private: 
	std::vector<T> data;
	std::size_t head = 0;
public:
	void push(const T& value) {
        data.push_back(value);
    }

	void push(T&& value) {
        data.push_back(std::move(value)); \
    }

    void pop() {
        if (empty()) 
            throw std::out_of_range("Stack empty");
        ++head;
        if (head == data.size()) {
            data.clear();
            head = 0;
        }
        else if (head * 2 >= data.size()) {
            data.erase(data.begin(), data.begin() + head);
            head = 0;
        }
    }

    T& front() {
        if (empty()) 
            throw std::out_of_range("Stack empty");
        return data[head];
    }

    const T& front() const {
        if (empty())
            throw std::out_of_range("Stack empty");
        return data[head];
    }

    T& back() {
        if (empty()) 
            throw std::out_of_range("Stack empty");
        return data.back();
    }

    const T& back() const {
        if (empty())
            throw std::out_of_range("Stack empty");
        return data.back();
    }

    bool empty() const {
        return head == data.size(); 
    }

    std::size_t size() const {
        return data.size() - head; 
    }

    void swap(Queue& other) noexcept {
        data.swap(other.data);
        std::swap(head, other.head);
    }
};