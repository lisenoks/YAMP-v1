#pragma once

#include <cstddef>
#include <limits>
#include <stdexcept>

// Контейнер с собственным буфером. Индексы сохраняются при расширении.
template <typename T>
class Array {
public:
    Array() = default;
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;
    ~Array() { delete[] data_; }

    std::size_t size() const { return size_; }
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }
    T& back() { return data_[size_ - 1]; }
    void pop() { --size_; }

    std::size_t push(const T& item) {
        if (size_ == capacity_) {
            if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) {
                throw std::length_error("Превышен размер буфера");
            }
            const std::size_t capacity = capacity_ == 0 ? 16 : capacity_ * 2;
            T* expanded = new T[capacity];
            // Все используемые в Array типы копируются без выделения памяти.
            for (std::size_t i = 0; i < size_; ++i) {
                expanded[i] = data_[i];
            }
            expanded[size_] = item;
            delete[] data_;
            data_ = expanded;
            capacity_ = capacity;
        } else {
            data_[size_] = item;
        }
        return size_++;
    }

private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
