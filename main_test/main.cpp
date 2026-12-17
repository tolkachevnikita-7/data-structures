#include"List.h"
#include <iostream>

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

int main() {
    setlocale(LC_ALL, "Russian");
    
    List<int> list;
    for (int i = 0; i < 15; i++) {
        list.insert_front(i*2);
    }

    std::cout << "Исходный список: ";
    for (auto&& el : list) {
        std::cout << el << " ";
    }
    std::cout << "\nВ обратном порядке: ";
    print_reverse(list.get_first());

    std::cout << "После вызова функции: ";
    for (auto&& el : list) {
        std::cout << el << " ";
    }
    std::cout << "\n\n";

    return 0;
}