#ifndef LIBRARY_HASH_TABLE_H
#define LIBRARY_HASH_TABLE_H

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

// Bảng băm xử lý va chạm bằng separate chaining: mỗi ô băm là một danh sách.
// Dùng để quản lý độc giả theo CMND. Hàm băm: djb2. Tự mở rộng khi hệ số tải > 0.75.
template <typename V>
class HashTable {
    struct Entry {
        std::string key;
        V value;
    };

    std::vector<std::vector<Entry>> buckets_;
    size_t count_ = 0;

    static size_t hashKey(const std::string& s) {
        size_t h = 5381;
        for (unsigned char c : s) h = h * 33 + c;
        return h;
    }

    size_t indexOf(const std::string& key) const { return hashKey(key) % buckets_.size(); }

    void rehash(size_t newCapacity) {
        std::vector<std::vector<Entry>> old;
        old.swap(buckets_);
        buckets_.resize(newCapacity);
        for (auto& chain : old)
            for (auto& e : chain) buckets_[indexOf(e.key)].push_back(std::move(e));
    }

public:
    explicit HashTable(size_t capacity = 16) : buckets_(capacity ? capacity : 1) {}

    // Trả về true nếu thêm mới, false nếu cập nhật khóa đã có.
    bool put(const std::string& key, const V& value) {
        auto& chain = buckets_[indexOf(key)];
        for (auto& e : chain) {
            if (e.key == key) {
                e.value = value;
                return false;
            }
        }
        chain.push_back(Entry{key, value});
        ++count_;
        if (loadFactor() > 0.75) rehash(buckets_.size() * 2);
        return true;
    }

    const V* get(const std::string& key) const {
        const auto& chain = buckets_[indexOf(key)];
        for (const auto& e : chain)
            if (e.key == key) return &e.value;
        return nullptr;
    }

    V* get(const std::string& key) {
        return const_cast<V*>(static_cast<const HashTable*>(this)->get(key));
    }

    bool remove(const std::string& key) {
        auto& chain = buckets_[indexOf(key)];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->key == key) {
                chain.erase(it);
                --count_;
                return true;
            }
        }
        return false;
    }

    size_t size() const { return count_; }
    size_t bucketCount() const { return buckets_.size(); }
    double loadFactor() const { return static_cast<double>(count_) / static_cast<double>(buckets_.size()); }

    // Độ dài chuỗi va chạm dài nhất (dùng cho báo cáo).
    size_t longestChain() const {
        size_t m = 0;
        for (const auto& c : buckets_) m = std::max(m, c.size());
        return m;
    }

    template <typename F>
    void forEach(F f) const {
        for (const auto& chain : buckets_)
            for (const auto& e : chain) f(e.key, e.value);
    }

    void clear() {
        for (auto& c : buckets_) c.clear();
        count_ = 0;
    }
};

#endif
