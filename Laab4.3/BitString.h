#pragma once
#include "Array.h"

class BitString : public Array {
public:
    BitString(int s = 0, unsigned char initVal = 0);

    // Перевизначення віртуального додавання (Додавання двійкових чисел з перенесенням)
    BitString* add(const Array& other) const override;

    // Традиційні побітові операції
    BitString* bitAnd(const BitString& other) const;
    BitString* bitOr(const BitString& other) const;
    BitString* bitXor(const BitString& other) const;
    BitString* bitNot() const;

    // Зсуви
    void shiftLeft(int shiftCount);
    void shiftRight(int shiftCount);

    void print() const override;
};
