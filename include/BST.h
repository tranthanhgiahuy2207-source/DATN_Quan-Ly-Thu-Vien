#ifndef LIBRARY_BST_H
#define LIBRARY_BST_H

#include <algorithm>
#include <cstddef>

// Cây nhị phân tìm kiếm thường (không cân bằng).
// Dùng để in danh mục sách theo tên bằng duyệt in-order.
template <typename K, typename V>
class BST {
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr) {}
    };

    Node* root_ = nullptr;
    size_t size_ = 0;

    static int heightOf(const Node* n) { return n ? 1 + std::max(heightOf(n->left), heightOf(n->right)) : 0; }

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    Node* insertNode(Node* n, const K& k, const V& v, bool& added) {
        if (!n) {
            added = true;
            ++size_;
            return new Node(k, v);
        }
        if (k < n->key) n->left = insertNode(n->left, k, v, added);
        else if (n->key < k) n->right = insertNode(n->right, k, v, added);
        else n->value = v;
        return n;
    }

    Node* removeNode(Node* n, const K& k, bool& removed) {
        if (!n) return nullptr;
        if (k < n->key) n->left = removeNode(n->left, k, removed);
        else if (n->key < k) n->right = removeNode(n->right, k, removed);
        else {
            removed = true;
            if (!n->left) {
                Node* r = n->right;
                delete n;
                --size_;
                return r;
            }
            if (!n->right) {
                Node* l = n->left;
                delete n;
                --size_;
                return l;
            }
            Node* succ = n->right;
            while (succ->left) succ = succ->left;
            K succKey = succ->key;
            n->key = succKey;
            n->value = succ->value;
            bool dummy = false;
            n->right = removeNode(n->right, succKey, dummy);
        }
        return n;
    }

    template <typename F>
    static void inorderImpl(const Node* n, F& f) {
        if (!n) return;
        inorderImpl(n->left, f);
        f(n->key, n->value);
        inorderImpl(n->right, f);
    }

public:
    BST() = default;
    ~BST() { destroy(root_); }
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(const K& key, const V& value) {
        bool added = false;
        root_ = insertNode(root_, key, value, added);
        return added;
    }

    bool remove(const K& key) {
        bool removed = false;
        root_ = removeNode(root_, key, removed);
        return removed;
    }

    const V* find(const K& key) const {
        const Node* cur = root_;
        while (cur) {
            if (key < cur->key) cur = cur->left;
            else if (cur->key < key) cur = cur->right;
            else return &cur->value;
        }
        return nullptr;
    }

    V* find(const K& key) {
        return const_cast<V*>(static_cast<const BST*>(this)->find(key));
    }

    size_t size() const { return size_; }
    int height() const { return heightOf(root_); }

    void clear() {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    template <typename F>
    void inorder(F f) const { inorderImpl(root_, f); }
};

#endif
