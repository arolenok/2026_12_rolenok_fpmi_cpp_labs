#pragma once
#include <cstddef>
#include <initializer_list>
#include <iostream>

class Vector {
private:
    int* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
public:
    Vector();
    Vector(std::size_t size);
    Vector(std::initializer_list<int> values);
    Vector(const Vector& other);

    Vector& operator=(const Vector& other);

    ~Vector();

    void Swap(Vector& other);

    int& operator[](std::size_t index);
    const int& operator[](std::size_t index) const;

    int& At(std::size_t index);
    const int& At(std::size_t index) const;

    std::size_t Size() const;
    std::size_t Capacity() const;
    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(std::size_t capacity);
};

std::ostream& operator<<(std::ostream& out, const Vector& vector);