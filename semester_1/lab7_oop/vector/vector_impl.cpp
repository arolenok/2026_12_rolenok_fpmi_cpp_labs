#include "vector_impl.h"
#include <stdexcept>
#include <utility>

Vector::Vector() = default;

Vector::Vector(const std::size_t size)
    : data_(size == 0 ? nullptr : new int[size]{}),
      size_(size),
      capacity_(size) {
}

Vector::Vector(const std::initializer_list<int> values)
    : Vector(values.size()) {
    std::size_t index = 0;
    for (const int value : values) {
        data_[index] = value;
        ++index;
    }
}

Vector::Vector(const Vector &other)
    : data_(other.capacity_ == 0 ? nullptr : new int[other.capacity_]),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Vector& Vector::operator=(const Vector &other) {
    if (this != &other) {
        Vector copy(other);
        Swap(copy);
    }
    return *this;
}

Vector::~Vector() {
    delete[] data_;
}

void Vector::Swap(Vector &other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

int& Vector::operator[](const std::size_t index) {
    return data_[index];
}

const int& Vector::operator[](const std::size_t index) const {
    return data_[index];
}

int &Vector::At(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }
    return data_[index];
}

const int& Vector::At(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }
    return data_[index];
}

std::size_t Vector::Size() const {
    return size_;
}

std::size_t Vector::Capacity() const {
    return capacity_;
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    }

    data_[size_] = value;
    ++size_;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}

void Vector::Clear() {
    size_ = 0;
}

void Vector::Reserve(std::size_t capacity) {
    if (capacity <= capacity_) {
        return;
    }

    int* new_data = new int[capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }

    delete[] data_;
    data_ = new_data;
    capacity_ = capacity;
}

std::ostream& operator<<(std::ostream& out, const Vector& vector) {
    out << '[';
    for (std::size_t i = 0; i < vector.Size(); ++i) {
        if (i != 0) {
            out << ", ";
        }
        out << vector[i];
    }
    out << ']';
    return out;
}