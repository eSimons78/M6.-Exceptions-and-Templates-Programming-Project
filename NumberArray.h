#ifndef NUMBERARRAY_H
#define NUMBERARRAY_H

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <type_traits>

template <typename T>
class NumberArray {
private:
    T* data_;
    int size_;

    void checkIndex(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("The index is out of the bounds of the array, number not stored");
        }
    }

public:
    // Default constructor (size 10)
    NumberArray() : data_(nullptr), size_(10) {
        data_ = new T[size_];
        for (int i = 0; i < size_; ++i) data_[i] = T{};
    }

    // Constructor with parameter
    explicit NumberArray(int size) : data_(nullptr), size_(size) {
        if (size_ <= 0) size_ = 10;
        data_ = new T[size_];
        for (int i = 0; i < size_; ++i) data_[i] = T{};
    }

    // Copy constructor
    NumberArray(const NumberArray& other) : data_(nullptr), size_(other.size_) {
        data_ = new T[size_];
        for (int i = 0; i < size_; ++i) data_[i] = other.data_[i];
    }

    // Assignment operator
    NumberArray& operator=(const NumberArray& other) {
        if (this == &other) return *this;
        delete[] data_;
        size_ = other.size_;
        data_ = new T[size_];
        for (int i = 0; i < size_; ++i) data_[i] = other.data_[i];
        return *this;
    }

    // Destructor
    ~NumberArray() {
        delete[] data_;
        std::cout << "The destructor is running\n";
    }

    int getSize() const { return size_; }

    // Mutator
    void setNumber(int index, T value) {
        checkIndex(index);
        data_[index] = value;
    }

    // Accessor
    T getNumber(int index) const {
        checkIndex(index);
        return data_[index];
    }

    T getMin() const {
        if (size_ <= 0) return T{};
        T m = data_[0];
        for (int i = 1; i < size_; ++i) if (data_[i] < m) m = data_[i];
        return m;
    }

    T getMax() const {
        if (size_ <= 0) return T{};
        T m = data_[0];
        for (int i = 1; i < size_; ++i) if (data_[i] > m) m = data_[i];
        return m;
    }

    double getAvg() const {
        if (size_ <= 0) return 0.0;
        long double sum = 0.0;
        for (int i = 0; i < size_; ++i) sum += static_cast<long double>(data_[i]);
        return static_cast<double>(sum / size_);
    }

    void print() const {
        if constexpr (std::is_floating_point_v<T>) {
            std::cout << std::fixed << std::setprecision(1);
        }
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[i] << (i == size_ - 1 ? "" : " ");
        }
        std::cout << "\n";
    }
};

#endif
