#pragma once

#include <cstddef>
#include <functional>
#include <vector>
#include "Queue.h"
#include "Stack.h"

template <typename T, typename Compare = std::less<T>>
void sortStack(stack<T>& src, Compare comp = Compare()) {
    stack<T> tmp;
    while (!src.empty()) {
        T cur = src.top();
        src.pop();
        while (!tmp.empty() && comp(cur, tmp.top())) {
            src.push(tmp.top());
            tmp.pop();
        }
        tmp.push(cur);
    }
    while (!tmp.empty()) {
        src.push(tmp.top());
        tmp.pop();
    }
}

template <typename T, typename Compare = std::less<T>>
void sortWithTwoStacks(std::vector<T>& v, Compare comp = Compare()) {
    stack<T> s;
    for (const T& x : v)
        s.push(x);
    sortStack(s, comp);
    for (std::size_t i = 0; i < v.size(); ++i) {
        v[i] = s.top();
        s.pop();
    }
}