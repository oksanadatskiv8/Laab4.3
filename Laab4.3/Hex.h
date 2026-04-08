#pragma once
#include "Array.h"

class Hex : public Array {
public:
    Hex(int s = 0, unsigned char initVal = 0);

    // Перевизначення віртуального додавання (Додавання шістнадцяткових чисел з перенесенням)
    Hex* add(const Array& other) const override;

    // Операція порівняння (більше)
    bool isGreaterThan(const Hex& other) const;

    void print() const override;
};
