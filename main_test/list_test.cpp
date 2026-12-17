#include <gtest/gtest.h>
#include <vector>
#include <utility> 
#include "list.h"  

template <typename T>
std::vector<T> to_vector(const List<T>& list) {
    std::vector<T> res;
    for (auto&& el : list) {
        res.push_back(el);
    }
    return res;
}

template <class Node>
Node* reverse_list(Node* first) {
    Node* prev = nullptr;
    Node* cur = first;
    while (cur) {
        Node* next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

template <class Node>
void print_reverse(Node* first) {
    if (!first) return;

    Node* rev_first = reverse_list(first);

    Node* cur = rev_first;
    while (cur) {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
    std::cout << "\n";

    reverse_list(rev_first);
}

TEST(ListConstructorsTest, DefaultConstructorCreatesEmptyList) {
    List<int> list;
    EXPECT_EQ(list.get_first(), nullptr);
    EXPECT_EQ(list.begin(), list.end());
}

TEST(ListConstructorsTest, FillConstructorWorksCorrectly) {
    List<int> list(4, 42);
    std::vector<int> expected = { 42, 42, 42, 42 };
    EXPECT_EQ(to_vector(list), expected);
}

TEST(ListConstructorsTest, FillConstructorWithZeroOrNegativeSize) {
    List<int> list_zero(0, 10);
    List<int> list_neg(-5, 10);
    EXPECT_EQ(list_zero.get_first(), nullptr);
    EXPECT_EQ(list_neg.get_first(), nullptr);
}

// 2. Тесты вставки и удаления
TEST(ListModifiersTest, InsertFrontAddsElementsInReverseOrder) {
    List<int> list;
    list.insert_front(30);
    list.insert_front(20);
    list.insert_front(10);

    std::vector<int> expected = { 10, 20, 30 };
    EXPECT_EQ(to_vector(list), expected);
}

TEST(ListModifiersTest, InsertAfterIteratorWorks) {
    List<int> list;
    auto it = list.insert_front(10); 
    it = list.insert(it, 30);        
    list.insert(list.begin(), 20);

    std::vector<int> expected = { 10, 20, 30 };
    EXPECT_EQ(to_vector(list), expected);

    auto null_it = list.insert(list.end(), 99);
    EXPECT_EQ(null_it, list.end());
}

TEST(ListModifiersTest, PopFrontAndEraseAfter) {
    List<int> list;
    list.insert_front(40);
    list.insert_front(30);
    list.insert_front(20);
    list.insert_front(10);

    list.pop_front();     
    EXPECT_EQ(to_vector(list), (std::vector<int>{20, 30, 40}));

    list.erase_after(list.begin()); 
    EXPECT_EQ(to_vector(list), (std::vector<int>{20, 40}));

    List<int> empty_list;
    EXPECT_NO_THROW(empty_list.pop_front());
}

TEST(ListIteratorTest, RangeBasedForModification) {
    List<int> list;
    list.insert_front(3);
    list.insert_front(2);
    list.insert_front(1);

    for (auto& el : list) {
        el *= 10;
    }

    std::vector<int> expected = { 10, 20, 30 };
    EXPECT_EQ(to_vector(list), expected);
}

TEST(ListRuleOfFiveTest, DeepCopyConstructor) {
    List<int> original;
    original.insert_front(2);
    original.insert_front(1);

    List<int> copy(original);
    *copy.begin() = 999;

    EXPECT_EQ(to_vector(original), (std::vector<int>{1, 2}));
    EXPECT_EQ(to_vector(copy), (std::vector<int>{999, 2}));
}

TEST(ListRuleOfFiveTest, CopyEmptyList) {
    List<int> empty;
    List<int> copy(empty);
    EXPECT_EQ(copy.get_first(), nullptr);
}

TEST(ListRuleOfFiveTest, MoveConstructorStealsResources) {
    List<int> source;
    source.insert_front(20);
    source.insert_front(10);

    List<int> dest(std::move(source));

    EXPECT_EQ(to_vector(dest), (std::vector<int>{10, 20}));
    EXPECT_EQ(source.get_first(), nullptr);
}

TEST(ListRuleOfFiveTest, AssignmentAndSwap) {
    List<int> a;
    a.insert_front(1);

    List<int> b;
    b.insert_front(3);
    b.insert_front(2);

    a.swap(b);
    EXPECT_EQ(to_vector(a), (std::vector<int>{2, 3}));
    EXPECT_EQ(to_vector(b), (std::vector<int>{1}));

    b = a; 
    EXPECT_EQ(to_vector(b), (std::vector<int>{2, 3}));
}

TEST(Task10PrintReverseTest, PrintsReverseAndPreservesOriginalOrder) {
    List<int> list;
    list.insert_front(30);
    list.insert_front(20);
    list.insert_front(10);

    testing::internal::CaptureStdout();
    print_reverse(list.get_first());
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "30 20 10 \n");
    EXPECT_EQ(to_vector(list), (std::vector<int>{10, 20, 30}));
}

TEST(Task10PrintReverseTest, SingleElementList) {
    List<int> list;
    list.insert_front(42);

    testing::internal::CaptureStdout();
    print_reverse(list.get_first());
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(output, "42 \n");
    EXPECT_EQ(to_vector(list), (std::vector<int>{42}));
}


TEST(Task10PrintReverseTest, StressTestLargeList) {
    const int N = 100000;
    List<int> list;
    auto it = list.insert_front(0);
    for (int i = 1; i < N; ++i) {
        it = list.insert(it, i);
    }

    testing::internal::CaptureStdout();
    ASSERT_NO_THROW(print_reverse(list.get_first()));
    testing::internal::GetCapturedStdout();

    EXPECT_EQ(*list.begin(), 0);
}
