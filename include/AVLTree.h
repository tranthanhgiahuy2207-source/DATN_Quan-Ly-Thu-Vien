#ifndef LIBRARY_AVL_TREE_H
#define LIBRARY_AVL_TREE_H

#include <algorithm>
#include <cstddef>

// Cây AVL: cây nhị phân tìm kiếm tự cân bằng.
// Dùng để quản lý sách theo Mã ISBN. Thêm / tìm / xóa đều O(log n).
template <typename K, typename V>
class AVLTree {
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        int height;
        Node(const K& k, const V& v) : key(k), value(v), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root_ = nullptr;
    size_t size_ = 0;

    static int heightOf(const Node* n) { return n ? n->height : 0; }
    static void updateHeight(Node* n) { n->height = 1 + std::max(heightOf(n->left), heightOf(n->right)); }
    static int balanceOf(const Node* n) { return n ? heightOf(n->left) - heightOf(n->right) : 0; }

    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;
    }
    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }
    // Cân bằng lại nút n sau khi thêm/xóa (4 trường hợp LL, LR, RR, RL).
    static Node* rebalance(Node* n) {
        updateHeight(n);
        int b = balanceOf(n);
        if (b > 1) {
            if (balanceOf(n->left) < 0) n->left = rotateLeft(n->left);   // LR
            return rotateRight(n);                                         // LL
        }
        if (b < -1) {
            if (balanceOf(n->right) > 0) n->right = rotateRight(n->right); // RL
            return rotateLeft(n);                                          // RR
        }
        return n;
    }

    Node* insertNode(Node* n, const K& k, const V& v, bool& added) {
        if (!n) {
            added = true;
            ++size_;
            return new Node(k, v);
        }
        if (k < n->key) n->left = insertNode(n->left, k, v, added);
        else if (n->key < k) n->right = insertNode(n->right, k, v, added);
        else {
            n->value = v;  // khóa đã tồn tại: cập nhật giá trị
            return n;
        }
        return rebalance(n);
    }

    Node* removeNode(Node* n, const K& k, bool& removed) {
        if (!n) return nullptr;
        if (k < n->key) n->left = removeNode(n->left, k, removed);
        else if (n->key < k) n->right = removeNode(n->right, k, removed);
        else {
            removed = true;
            if (!n->left || !n->right) {
                Node* child = n->left ? n->left : n->right;
                delete n;
                --size_;
                return child;
            }
            // Hai con: thay bằng nút kế thừa (nhỏ nhất bên phải), rồi xóa nút đó.
            Node* succ = n->right;
            while (succ->left) succ = succ->left;
            K succKey = succ->key;
            n->key = succKey;
            n->value = succ->value;
            bool dummy = false;
            n->right = removeNode(n->right, succKey, dummy);
        }
        return rebalance(n);
    }

    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    template <typename F>
    static void inorderImpl(const Node* n, F& f) {
        if (!n) return;
        inorderImpl(n->left, f);
        f(n->key, n->value);
        inorderImpl(n->right, f);
    }

public:
    AVLTree() = default;
    ~AVLTree() { destroy(root_); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Trả về true nếu thêm mới, false nếu chỉ cập nhật giá trị.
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
        return const_cast<V*>(static_cast<const AVLTree*>(this)->find(key));
    }

    size_t size() const { return size_; }
    int height() const { return heightOf(root_); }

    void clear() {
        destroy(root_);
        root_ = nullptr;
        size_ = 0;
    }

    // Duyệt theo thứ tự tăng dần của khóa (in-order).
    template <typename F>
    void inorder(F f) const { inorderImpl(root_, f); }
};

#endif
