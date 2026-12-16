#include <gtest/gtest.h>

#include <algorithm>
#include <functional>
#include <random>
#include <string>
#include <vector>

#include "Queue.h"
#include "Stack.h"
#include "TwoStackSort.h"

namespace {

    template <typename T>
    stack<T> makeStack(const std::vector<T>& v)
    {
        stack<T> s;
        for (const T& x : v) s.push(x);
        return s;
    }

    // Извлекает все элементы стека, начиная с вершины
    template <typename T>
    std::vector<T> drain(stack<T>& s)
    {
        std::vector<T> r;
        while (!s.empty()) {
            r.push_back(s.top());
            s.pop();
        }
        return r;
    }

    template <typename T>
    std::vector<T> drain(Queue<T>& q)
    {
        std::vector<T> r;
        while (!q.empty()) {
            r.push_back(q.front());
            q.pop();
        }
        return r;
    }

    std::vector<int> randomVector(std::size_t n, int lo, int hi, unsigned seed)
    {
        std::mt19937 gen(seed);
        std::uniform_int_distribution<int> dist(lo, hi);
        std::vector<int> v(n);
        for (int& x : v) x = dist(gen);
        return v;
    }

    struct Student {
        std::string name;
        int score;
    };

}  // namespace

// ---------- sortStack ----------

TEST(SortStack, can_sort_empty_stack)
{
    stack<int> s;
    ASSERT_NO_THROW(sortStack(s));
    EXPECT_TRUE(s.empty());
}

TEST(SortStack, can_sort_stack_with_one_element)
{
    stack<int> s = makeStack<int>({ 5 });
    sortStack(s);
    EXPECT_EQ(1u, s.size());
    EXPECT_EQ(5, s.top());
}

TEST(SortStack, minimum_is_on_top_after_sort)
{
    stack<int> s = makeStack<int>({ 3, 1, 4, 1, 5, 9, 2, 6 });
    sortStack(s);
    EXPECT_EQ(1, s.top());
}

TEST(SortStack, elements_are_popped_in_ascending_order)
{
    stack<int> s = makeStack<int>({ 3, 1, 4, 1, 5, 9, 2, 6 });
    sortStack(s);
    EXPECT_EQ((std::vector<int>{1, 1, 2, 3, 4, 5, 6, 9}), drain(s));
}

TEST(SortStack, size_is_kept_after_sort)
{
    stack<int> s = makeStack<int>({ 3, 1, 2 });
    sortStack(s);
    EXPECT_EQ(3u, s.size());
}

TEST(SortStack, can_sort_already_sorted_stack)
{
    // на вершине уже минимум
    stack<int> s = makeStack<int>({ 5, 4, 3, 2, 1 });
    sortStack(s);
    EXPECT_EQ((std::vector<int>{1, 2, 3, 4, 5}), drain(s));
}

TEST(SortStack, can_sort_reverse_sorted_stack)
{
    stack<int> s = makeStack<int>({ 1, 2, 3, 4, 5 });
    sortStack(s);
    EXPECT_EQ((std::vector<int>{1, 2, 3, 4, 5}), drain(s));
}

TEST(SortStack, can_sort_stack_with_equal_elements)
{
    stack<int> s = makeStack<int>({ 7, 7, 7, 7 });
    sortStack(s);
    EXPECT_EQ((std::vector<int>{7, 7, 7, 7}), drain(s));
}

TEST(SortStack, can_sort_stack_with_negative_numbers)
{
    stack<int> s = makeStack<int>({ 0, -5, 3, -1, 2, -10 });
    sortStack(s);
    EXPECT_EQ((std::vector<int>{-10, -5, -1, 0, 2, 3}), drain(s));
}

TEST(SortStack, can_sort_in_descending_order_with_comparator)
{
    stack<int> s = makeStack<int>({ 3, 1, 4, 1, 5 });
    sortStack(s, std::greater<int>());
    EXPECT_EQ(5, s.top());
    EXPECT_EQ((std::vector<int>{5, 4, 3, 1, 1}), drain(s));
}

TEST(SortStack, can_sort_strings)
{
    stack<std::string> s = makeStack<std::string>({ "pear", "apple", "fig", "banana" });
    sortStack(s);
    EXPECT_EQ((std::vector<std::string>{"apple", "banana", "fig", "pear"}), drain(s));
}

TEST(SortStack, can_sort_doubles)
{
    stack<double> s = makeStack<double>({ 2.5, -1.5, 0.0, 10.25 });
    sortStack(s);
    EXPECT_EQ((std::vector<double>{-1.5, 0.0, 2.5, 10.25}), drain(s));
}

TEST(SortStack, can_sort_custom_type_with_custom_comparator)
{
    stack<Student> s;
    s.push({ "Anna", 90 });
    s.push({ "Boris", 70 });
    s.push({ "Vera", 80 });
    sortStack(s, [](const Student& a, const Student& b) { return a.score < b.score; });
    std::vector<Student> r = drain(s);
    ASSERT_EQ(3u, r.size());
    EXPECT_EQ("Boris", r[0].name);
    EXPECT_EQ("Vera", r[1].name);
    EXPECT_EQ("Anna", r[2].name);
}

TEST(SortStack, result_matches_std_sort_on_random_data)
{
    for (unsigned seed = 1; seed <= 5; ++seed) {
        std::vector<int> data = randomVector(300, -50, 50, seed);
        std::vector<int> expected = data;
        std::sort(expected.begin(), expected.end());
        stack<int> s = makeStack(data);
        sortStack(s);
        ASSERT_EQ(expected, drain(s)) << "seed " << seed;
    }
}

TEST(SortStack, can_sort_large_stack)
{
    std::vector<int> data = randomVector(1500, -1000, 1000, 42);
    std::vector<int> expected = data;
    std::sort(expected.begin(), expected.end());
    stack<int> s = makeStack(data);
    sortStack(s);
    EXPECT_EQ(expected, drain(s));
}

TEST(SortStack, stack_can_be_used_after_sort)
{
    stack<int> s = makeStack<int>({ 3, 1, 2 });
    sortStack(s);
    s.push(0);
    EXPECT_EQ(0, s.top());
    EXPECT_EQ(4u, s.size());
}

// ---------- sortWithTwoStacks ----------

TEST(SortWithTwoStacks, can_sort_empty_vector)
{
    std::vector<int> v;
    ASSERT_NO_THROW(sortWithTwoStacks(v));
    EXPECT_TRUE(v.empty());
}

TEST(SortWithTwoStacks, can_sort_vector_with_one_element)
{
    std::vector<int> v = { 1 };
    sortWithTwoStacks(v);
    EXPECT_EQ((std::vector<int>{1}), v);
}

TEST(SortWithTwoStacks, sorts_in_ascending_order_by_default)
{
    std::vector<int> v = { 5, 2, 9, 1, 5, 6, -3, 0, 8 };
    sortWithTwoStacks(v);
    EXPECT_EQ((std::vector<int>{-3, 0, 1, 2, 5, 5, 6, 8, 9}), v);
}

TEST(SortWithTwoStacks, sorts_in_descending_order_with_greater)
{
    std::vector<int> v = { 5, 2, 9, 1, 5, 6, -3, 0, 8 };
    sortWithTwoStacks(v, std::greater<int>());
    EXPECT_EQ((std::vector<int>{9, 8, 6, 5, 5, 2, 1, 0, -3}), v);
}

TEST(SortWithTwoStacks, can_sort_vector_of_strings)
{
    std::vector<std::string> v = { "pear", "apple", "fig" };
    sortWithTwoStacks(v);
    EXPECT_EQ((std::vector<std::string>{"apple", "fig", "pear"}), v);
}

TEST(SortWithTwoStacks, size_is_kept)
{
    std::vector<int> v = randomVector(100, 0, 10, 7);
    sortWithTwoStacks(v);
    EXPECT_EQ(100u, v.size());
}

TEST(SortWithTwoStacks, result_matches_std_sort_on_random_data)
{
    for (unsigned seed = 1; seed <= 5; ++seed) {
        std::vector<int> v = randomVector(400, -100, 100, seed);
        std::vector<int> expected = v;
        std::sort(expected.begin(), expected.end());
        sortWithTwoStacks(v);
        ASSERT_EQ(expected, v) << "seed " << seed;
    }
}

// ---------- sortQueue ----------

TEST(SortQueue, can_sort_empty_queue)
{
    Queue<int> q;
    ASSERT_NO_THROW(sortQueue(q));
    EXPECT_TRUE(q.empty());
}

TEST(SortQueue, elements_are_dequeued_in_ascending_order)
{
    Queue<int> q;
    for (int x : {4, 7, 1, 3, 1, 9}) q.push(x);
    sortQueue(q);
    EXPECT_EQ((std::vector<int>{1, 1, 3, 4, 7, 9}), drain(q));
}

TEST(SortQueue, front_is_minimum_and_back_is_maximum)
{
    Queue<int> q;
    for (int x : {4, 7, 1, 3}) q.push(x);
    sortQueue(q);
    EXPECT_EQ(1, q.front());
    EXPECT_EQ(7, q.back());
}

TEST(SortQueue, size_is_kept)
{
    Queue<int> q;
    for (int x : {4, 7, 1, 3}) q.push(x);
    sortQueue(q);
    EXPECT_EQ(4u, q.size());
}

TEST(SortQueue, can_sort_in_descending_order_with_comparator)
{
    Queue<int> q;
    for (int x : {4, 7, 1, 3}) q.push(x);
    sortQueue(q, std::greater<int>());
    EXPECT_EQ((std::vector<int>{7, 4, 3, 1}), drain(q));
}

TEST(SortQueue, can_sort_queue_with_popped_head)
{
    Queue<int> q;
    for (int x : {100, 200, 5, 3, 4}) q.push(x);
    q.pop();
    q.pop();
    sortQueue(q);
    EXPECT_EQ((std::vector<int>{3, 4, 5}), drain(q));
}

TEST(SortQueue, result_matches_std_sort_on_random_data)
{
    std::vector<int> data = randomVector(300, -50, 50, 11);
    Queue<int> q;
    for (int x : data) q.push(x);
    std::sort(data.begin(), data.end());
    sortQueue(q);
    EXPECT_EQ(data, drain(q));
}
