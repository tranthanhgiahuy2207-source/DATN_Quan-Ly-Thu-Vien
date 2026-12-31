#ifndef LIBRARY_LINKED_LIST_H
#define LIBRARY_LINKED_LIST_H

#include <cstddef>

// Danh sách liên kết đơn. Dùng để lưu danh sách phiếu mượn.
template <typename T>
class LinkedList {
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& d) : data(d), next(nullptr) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    size_t size_ = 0;

public:
    LinkedList() = default;
    ~LinkedList() { clear(); }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void pushBack(const T& value) {
        Node* n = new Node(value);
        if (tail_) tail_->next = n;
        else head_ = n;
        tail_ = n;
        ++size_;
    }

    // Trả về con trỏ đến phần tử đầu tiên thỏa pred, hoặc nullptr.
    template <typename Pred>
    T* findIf(Pred pred) {
        for (Node* p = head_; p; p = p->next)
            if (pred(p->data)) return &p->data;
        return nullptr;
    }

    // Xóa phần tử đầu tiên thỏa pred.
    template <typename Pred>
    bool removeIf(Pred pred) {
        Node* prev = nullptr;
        for (Node* p = head_; p; prev = p, p = p->next) {
            if (!pred(p->data)) continue;
            if (prev) prev->next = p->next;
            else head_ = p->next;
            if (tail_ == p) tail_ = prev;
            delete p;
            --size_;
            return true;
        }
        return false;
    }

    template <typename F>
    void forEach(F f) const {
        for (const Node* p = head_; p; p = p->next) f(p->data);
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void clear() {
        while (head_) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        tail_ = nullptr;
        size_ = 0;
    }
};

#endif
