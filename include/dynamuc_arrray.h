#ifndef LIBRARY_DYNAMIC_ARRAY_H
#define LIBRARY_DYNAMIC_ARRAY_H

#include <cstddef>
#include <stdexcept>

// Mảng động tự cài đặt (tăng gấp đôi sức chứa khi đầy).
// Dùng để lưu lịch sử giao dịch.
template <typename T>
class DynamicArray {
    T* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void grow(size_t newCapacity) {
        T* nd = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        capacity_ = newCapacity;
    }

public:
    DynamicArray() = default;
    ~DynamicArray() { delete[] data_; }
    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    void push_back(const T& value) {
        if (size_ == capacity_) grow(capacity_ == 0 ? 8 : capacity_ * 2);
        data_[size_++] = value;
    }

    T& at(size_t i) {
        if (i >= size_) throw std::out_of_range("DynamicArray::at");
        return data_[i];
    }

    const T& at(size_t i) const {
        if (i >= size_) throw std::out_of_range("DynamicArray::at");
        return data_[i];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }
    void clear() { size_ = 0; }

    template <typename F>
    void forEach(F f) const {
        for (size_t i = 0; i < size_; ++i) f(data_[i]);
    }
};

#endif
