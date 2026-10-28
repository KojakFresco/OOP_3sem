#include "fraction_set.h"

#include <algorithm>


namespace {
    [[nodiscard]] Fraction* resize_array(Fraction* arr, std::size_t& capacity) {
        const std::size_t new_capacity = capacity * 2;
        auto* new_arr = new Fraction[new_capacity];
        std::copy_n(arr, capacity, new_arr);
        delete[] arr;
        capacity = new_capacity;
        return new_arr;
    }
}

FractionSet::FractionSet() {
    m_data = nullptr;
    m_capacity = 0;
    m_size = 0;
}

FractionSet::FractionSet(const FractionSet& other) {
    m_data = new Fraction[other.m_size];
    std::copy_n(other.m_data, other.m_size, m_data);
    m_size = other.m_size;
    m_capacity = m_size;
}

FractionSet::FractionSet(FractionSet&& other) noexcept : m_data(other.m_data), m_size(other.m_size),
                                                         m_capacity(other.m_capacity) {
    other.m_data = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

void FractionSet::swap(FractionSet& other) noexcept {
    using std::swap;
    swap(m_data, other.m_data);
    swap(m_size, other.m_size);
    swap(m_capacity, other.m_capacity);
}

FractionSet& FractionSet::operator=(FractionSet other) {
    this->swap(other);
    return *this;
}

FractionSet::~FractionSet() {
    delete[] m_data;
}

bool FractionSet::add(const Fraction& new_el) {
    for (int i = 0; i < m_size; ++i) {
        if (m_data[i] == new_el) return false;
    }
    if (m_capacity == 0) {
        m_capacity = 1;
        m_data = new Fraction[m_capacity];
    } else if (m_size > m_capacity - 1) {
        m_data = resize_array(m_data, m_capacity);
    }
    m_data[m_size] = Fraction(new_el);
    ++m_size;
    return true;
}

bool FractionSet::remove(const Fraction& fraction) {
    for (int i = 0; i < m_size; ++i) {
        if (m_data[i] != fraction) {
            continue;
        }
        m_data[i] = m_data[m_size - 1];
        m_data[m_size - 1] = Fraction();
        --m_size;
        return true;
    }
    return false;
}

[[nodiscard]] bool FractionSet::contains(const Fraction& fraction) const {
    for (int i = 0; i < m_size; ++i) {
        if (m_data[i] == fraction) return true;
    }
    return false;
}
bool FractionSet::operator()(const Fraction& fraction) const {
    return contains(fraction);
}

[[nodiscard]] std::size_t FractionSet::size() const {
    return m_size;
}

[[nodiscard]] bool FractionSet::empty() const {
    return m_size == 0;
}

FractionSet& FractionSet::operator+=(const Fraction& fraction) {
    add(fraction);
    return *this;
}
FractionSet& FractionSet::operator-=(const Fraction& fraction) {
    remove(fraction);
    return *this;
}

FractionSet FractionSet::operator|(const FractionSet& other) const {
    auto res = FractionSet(*this);
    for (int i = 0; i < other.size(); ++i) {
        res.add(other.m_data[i]);
    }
    return res;
}
FractionSet FractionSet::operator&(const FractionSet& other) const {
    auto res = FractionSet(*this);
    for (int i = 0; i < m_size; ++i) {
        if (!other.contains(m_data[i])) res.remove(m_data[i]);
    }
    return res;
}
FractionSet FractionSet::operator-(const FractionSet& other) const {
    auto res = FractionSet(*this);
    for (int i = 0; i < other.m_size; ++i) {
        if (res.contains(other.m_data[i]))
            res.remove(other.m_data[i]);
    }
    return res;
}

bool FractionSet::operator==(const FractionSet& other) const {
    if (m_size != other.m_size) return false;
    for (int i = 0; i < m_size; ++i) {
        bool has = false;
        for (int j = 0; j < m_size; ++j) {
            if (m_data[i] == other.m_data[j]) {
                has = true;
                break;
            }
        }
        if (!has) return false;
    }
    return true;
}
bool FractionSet::operator!=(const FractionSet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const FractionSet& set) {
    if (set.empty()) {
        os << "{}";
        return os;
    }
    os << "{ ";
    for (int i = 0; i < set.m_size; ++i) {
        if (i != 0) {
            os << ", ";
        }
        os << set.m_data[i];
    }
    os << " }";
    return os;
}
