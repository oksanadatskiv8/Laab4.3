#include "Hex.h"

Hex::Hex(int s, unsigned char initVal) : Array(s, initVal % 16) {}

// "Довге" додавання у шістнадцятковій системі
Hex* Hex::add(const Array& other) const {
    int maxSize = max(size, other.getSize());
    Hex* res = new Hex(maxSize, 0);

    int carry = 0;
    for (int i = 0; i < maxSize; ++i) {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.getSize()) ? other[i] : 0;

        int sum = a + b + carry;
        (*res)[i] = sum % 16;
        carry = sum / 16;
    }

    // Якщо є перенесення в кінці
    if (carry > 0 && maxSize < MAX_SIZE) {
        res->data[maxSize] = carry;
        res->size = maxSize + 1;
    }
    return res;
}

bool Hex::isGreaterThan(const Hex& other) const {
    if (size != other.size) return size > other.size;
    for (int i = size - 1; i >= 0; --i) {
        if (data[i] != other.data[i]) return data[i] > other.data[i];
    }
    return false; // рівні
}

void Hex::print() const {
    cout << "0x";
    if (size == 0) cout << "0";
    for (int i = size - 1; i >= 0; --i) {
        if (data[i] < 10) cout << (int)data[i];
        else cout << (char)('A' + (data[i] - 10));
    }
}