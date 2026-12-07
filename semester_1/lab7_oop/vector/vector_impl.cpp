#include "vector_impl.h"
#include <stdexcept>

Vector::Vector(size_t count) : size(count), capacity(count) {
    if (count > 0) {
        data = new int[count]();
    }
}

Vector::Vector(std::initializer_list<int> list) : size(list.size()), capacity(list.size()) {
    if (size > 0) {
        data = new int[size];
        size_t i = 0;
        for (int value : list) {
            data[i++] = value;
        }
    }
}

Vector::Vector(const Vector& other) : size(other.size), capacity(other.capacity) {
    if (capacity > 0) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
}

Vector& Vector::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }

    delete[] data;
    data = nullptr;
    size = other.size;
    capacity = other.capacity;

    if (capacity > 0) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    return *this;
}

Vector::~Vector() {
    delete[] data;
}

void Vector::Swap(Vector& other) {
    int* temp_data = data;
    data = other.data;
    other.data = temp_data;

    size_t temp_size = size;
    size = other.size;
    other.size = temp_size;

    size_t temp_cap = capacity;
    capacity = other.capacity;
    other.capacity = temp_cap;
}

int& Vector::operator[](size_t index) {
    return data[index];
}

const int& Vector::operator[](size_t index) const {
    return data[index];
}

int& Vector::At(size_t index) {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

size_t Vector::Size() const {
    return size;
}

size_t Vector::Capacity() const {
    return capacity;
}

void Vector::PushBack(int value) {
    if (size == capacity) {
        size_t new_cap = (capacity == 0) ? 1 : capacity * 2;
        Reserve(new_cap);
    }
    data[size++] = value;
}

void Vector::PopBack() {
    if (size > 0) {
        --size;
    }
}

void Vector::Clear() {
    size = 0;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity) {
        return;
    }

    int* new_data = new int[new_capacity];
    for (size_t i = 0; i < size; ++i) {
        new_data[i] = data[i];
    }

    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

std::ostream& operator<<(std::ostream& out, const Vector& v) {
    out << "[";
    for (size_t i = 0; i < v.Size(); ++i) {
        out << v[i];
        if (i + 1 < v.Size()) {
            out << ", ";
        }
    }
    out << "]";
    return out;
}