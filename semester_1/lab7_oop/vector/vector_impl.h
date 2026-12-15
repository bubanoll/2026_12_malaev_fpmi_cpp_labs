#pragma once
#include <initializer_list>
#include <iostream>

class Vector {
private:
    int* data = nullptr;
    size_t size = 0;
    size_t capacity = 0;

public:
    Vector() = default;
    explicit Vector(size_t count);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    Vector& operator=(const Vector& other);
    ~Vector();

    void Swap(Vector& other);

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& At(size_t index);
    const int& At(size_t index) const;

    size_t Size() const;
    size_t Capacity() const;

    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);
};

std::ostream& operator<<(std::ostream& out, const Vector& v);
