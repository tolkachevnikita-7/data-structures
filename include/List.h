#pragma once

template <class T>
class List { 
private:
    struct Node {
        T data = T{};
        Node* next = nullptr;
    };

    Node* first = nullptr;

public:
    class Iterator {
    private:
        Node* ptr;
        friend class List;

    public:
        Iterator(Node* p = nullptr) : ptr(p) {}

        T& operator*() const 
        {
            return ptr->data;
        }

        T* operator->() const 
        {
            return &(ptr->data);
        }

        Iterator& operator++() 
        { 
            if (ptr) {
                ptr = ptr->next;
            }
            return *this;
        }

        Iterator operator++(int) 
        { 
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const 
        {
            return ptr == other.ptr;
        }

        bool operator!=(const Iterator& other) const {
            return ptr != other.ptr;
        }
    };

    Iterator begin() const { return Iterator(first); }
    Iterator end() const { return Iterator(nullptr); }

    List() = default;

    List(int n, T value = T()) {
        if (n <= 0) return;

        Node* cur = new Node{ value, nullptr };
        first = cur;

        for (int i = 1; i < n; ++i) {
            Node* tmp = new Node{ value, nullptr };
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
        first = nullptr;
    }

    List(const List& other) {
        if (other.first == nullptr) return;

        Node* cur = other.first;
        Node* tmp = new Node{ cur->data, nullptr };
        first = tmp;
        cur = cur->next;

        while (cur) {
            Node* tmp2 = new Node{ cur->data, nullptr };
            tmp->next = tmp2;
            tmp = tmp2;
            cur = cur->next;
        }
    }

    void swap(List& other) noexcept {
        Node* tmp = first;
        first = other.first;
        other.first = tmp;
    }

    List& operator=(List other) noexcept {
        swap(other);
        return *this;
    }

    List(List&& other) noexcept : first(other.first) {
        other.first = nullptr;
    }

    Iterator insert(Iterator prev, const T& value) {
        if (prev.ptr == nullptr) {
            return Iterator(nullptr);
        }
        Node* save = prev.ptr->next;
        prev.ptr->next = new Node{ value, save };
        return Iterator(prev.ptr->next);
    }

    Iterator insert_front(const T& value) {
        first = new Node{ value, first };
        return Iterator(first);
    }

    Iterator erase_after(Iterator prev) {
        if (prev.ptr == nullptr || prev.ptr->next == nullptr) {
            return Iterator(nullptr);
        }
        Node* to_delete = prev.ptr->next;
        prev.ptr->next = to_delete->next;
        delete to_delete;
        return Iterator(prev.ptr->next);
    }

    void pop_front() {
        if (!first) return;
        Node* save = first->next;
        delete first;
        first = save;
    }

    Node* get_first() const {
        return first;
    }
};

