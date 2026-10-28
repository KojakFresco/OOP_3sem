#include "fraction_set.h"

#include <algorithm>

FractionSet::FractionSet() {
    m_data = new Fraction[0];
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
