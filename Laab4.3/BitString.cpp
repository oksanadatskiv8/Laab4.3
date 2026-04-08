#include "BitString.h"

BitString::BitString(int s, unsigned char initVal) : Array(s, initVal % 2) {}

// "Довге" двійкове додавання
BitString* BitString::add(const Array& other) const {
    int maxSize = max(size, other.getSize());
    BitString* res = new BitString(maxSize, 0);

    int carry = 0;
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.getSize()) ? other[i] : 0;

        int sum = a + b + carry;
        (*res)[i] = sum % 2;
        carry = sum / 2;
    }
    if (carry > 0 && maxSize < MAX_SIZE) {
        res->data[maxSize] = carry;
        res->size = maxSize + 1;
    }
    return res;
}

BitString* BitString::bitAnd(const BitString& other) const {
    int maxSize = max(size, other.size);
    BitString* res = new BitString(maxSize, 0);
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.size) ? other.data[i] : 0;
        (*res)[i] = a & b;
    }
    return res;
}

BitString* BitString::bitOr(const BitString& other) const {
    int maxSize = max(size, other.size);
    BitString* res = new BitString(maxSize, 0);
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.size) ? other.data[i] : 0;
        (*res)[i] = a | b;
    }
    return res;
}

BitString* BitString::bitXor(const BitString& other) const {
    int maxSize = max(size, other.size);
    BitString* res = new BitString(maxSize, 0);
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.size) ? other.data[i] : 0;
        (*res)[i] = a ^ b;
    }
    return res;
}

BitString* BitString::bitNot() const {
    BitString* res = new BitString(size, 0);
    for (int i = 0; i < size; ++i) {
        (*res)[i] = (data[i] == 0) ? 1 : 0;
    }
    return res;
}

void BitString::shiftLeft(int shiftCount) {
    if (size + shiftCount > MAX_SIZE) shiftCount = MAX_SIZE - size;
    for (int i = size - 1; i >= 0; --i) {
        data[i + shiftCount] = data[i];
    }
    for (int i = 0; i < shiftCount; ++i) {
        data[i] = 0;
    }
    size += shiftCount;
}

void BitString::shiftRight(int shiftCount) {
    if (shiftCount >= size) {
        size = 1; data[0] = 0; return;
    }
    for (int i = 0; i < size - shiftCount; ++i) {
        data[i] = data[i + shiftCount];
    }
    size -= shiftCount;
}

void BitString::print() const {
    if (size == 0) cout << "0";
    for (int i = size - 1; i >= 0; --i) {
        cout << (int)data[i];
    }
    cout << "b";
}