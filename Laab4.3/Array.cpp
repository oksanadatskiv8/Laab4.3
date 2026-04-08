#include "Array.h"
#include <stdexcept>

Array::Array(int s, unsigned char initVal) {
    size = (s > MAX_SIZE) ? MAX_SIZE : (s < 0 ? 0 : s);
    for (int i = 0; i < size; ++i) {
        data[i] = initVal;
    }
}

bool Array::rangeCheck(int index) const {
    return index >= 0 && index < size;
}

unsigned char& Array::operator[](int index) {
    if (!rangeCheck(index)) {
        throw out_of_range("Індекс поза межами масиву");
    }
    return data[index];
}

const unsigned char& Array::operator[](int index) const {
    if (!rangeCheck(index)) {
        throw out_of_range("Індекс поза межами масиву");
    }
    return data[index];
}

// Поелементне додавання базового масиву
Array* Array::add(const Array& other) const {
    int maxSize = max(size, other.size);
    Array* res = new Array(maxSize, 0);
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.size) ? other.data[i] : 0;
        res->data[i] = a + b;
    }
    return res;
}

void Array::print() const {
    cout << "[ ";
    for (int i = 0; i < size; ++i) {
        cout << (int)data[i] << " ";
    }
    cout << "]";
}