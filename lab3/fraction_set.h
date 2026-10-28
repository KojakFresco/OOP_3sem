#pragma once

#include "fraction.h"

class FractionSet {
    Fraction* m_data;
    std::size_t m_size;
    std::size_t m_capacity;

public:
    FractionSet();

    FractionSet(const FractionSet&);

    FractionSet(FractionSet&&) noexcept;

    virtual ~FractionSet();

    void swap(FractionSet&) noexcept;
    FractionSet& operator=(FractionSet);

    bool add(const Fraction&); // true – множество изменилось
    bool remove(const Fraction&); // true – элемент был и удалён
    [[nodiscard]] bool contains(const Fraction&) const;

    bool operator()(const Fraction&) const; // принадлежность

    [[nodiscard]] std::size_t size() const; // количество элементов
    [[nodiscard]] bool empty() const; // size() == 0

    FractionSet& operator+=(const Fraction&);

    FractionSet& operator-=(const Fraction&);

    FractionSet operator|(const FractionSet&) const; // объединение
    FractionSet operator&(const FractionSet&) const; // пересечение
    FractionSet operator-(const FractionSet&) const; // разность

    bool operator==(const FractionSet&) const;

    bool operator!=(const FractionSet&) const;

    friend std::ostream& operator<<(std::ostream&, const FractionSet&);
};
