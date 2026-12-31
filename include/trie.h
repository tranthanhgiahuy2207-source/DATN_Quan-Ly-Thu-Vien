#ifndef LIBRARY_TRIE_H
#define LIBRARY_TRIE_H

#include <algorithm>
#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

// CTDL TỰ TÌM HIỂU: Cây Trie (cây tiền tố).
// Mỗi cạnh là một byte của khóa. Dùng cho tính năng tìm sách theo tiền tố tên (autocomplete).
// Tìm tiền tố độ dài m mất O(m) + thời gian duyệt cây con kết quả.
class Trie {
    struct Node {
        std::map<unsigned char, std::unique_ptr<Node>> children;
        std::vector<std::string> values;  // giá trị (ISBN) của các khóa kết thúc tại nút này
    };

    std::unique_ptr<Node> root_;
    size_t size_ = 0;

    static void collect(const Node* n, std::vector<std::string>& out, size_t maxResults) {
        for (const auto& v : n->values) {
            if (out.size() >= maxResults) return;
            out.push_back(v);
        }
        for (const auto& kv : n->children) {
            if (out.size() >= maxResults) return;
            collect(kv.second.get(), out, maxResults);
        }
    }

public:
    Trie() : root_(new Node()) {}

    void insert(const std::string& key, const std::string& value) {
        Node* cur = root_.get();
        for (unsigned char c : key) {
            auto& child = cur->children[c];
            if (!child) child.reset(new Node());
            cur = child.get();
        }
        cur->values.push_back(value);
        ++size_;
    }

    bool remove(const std::string& key, const std::string& value) {
        Node* cur = root_.get();
        for (unsigned char c : key) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return false;
            cur = it->second.get();
        }
        auto pos = std::find(cur->values.begin(), cur->values.end(), value);
        if (pos == cur->values.end()) return false;
        cur->values.erase(pos);
        --size_;
        return true;
    }

    // Trả về tối đa maxResults giá trị có khóa bắt đầu bằng prefix, theo thứ tự từ điển.
    std::vector<std::string> startsWith(const std::string& prefix, size_t maxResults) const {
        std::vector<std::string> out;
        if (maxResults == 0) return out;
        const Node* cur = root_.get();
        for (unsigned char c : prefix) {
            auto it = cur->children.find(c);
            if (it == cur->children.end()) return out;
            cur = it->second.get();
        }
        collect(cur, out, maxResults);
        return out;
    }

    size_t size() const { return size_; }

    void clear() {
        root_.reset(new Node());
        size_ = 0;
    }
};

#endif
