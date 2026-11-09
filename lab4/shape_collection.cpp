#include "shape_collection.h"

namespace {
    Shape3d** resize_array(Shape3d** array, std::size_t& old_capacity) {
        std::size_t const new_capacity = old_capacity == 0 ? 1 : old_capacity * 2;
        auto* new_array = new Shape3d*[new_capacity];
        for (std::size_t i = 0; i < old_capacity; i++) {
            new_array[i] = array[i];
        }
        delete[] array;
        old_capacity = new_capacity;
        return new_array;
    }
}

ShapeCollection::ShapeCollection(ShapeCollection const& other) : m_size(other.m_size), m_capacity(other.m_size) {
    if (m_capacity != 0) {
        m_data = new Shape3d*[m_size];
        try {
            for (std::size_t i = 0; i < m_size; ++i) {
                m_data[i] = other.m_data[i]->clone();
            }
        } catch (...) {
            for (std::size_t i = 0; i < m_size; ++i) {
                if (m_data[i]) {
                    delete m_data[i];
                }
            }
            delete[] m_data;

            throw;
        }
    } else {
        m_data = nullptr;
    }
}

ShapeCollection::ShapeCollection(ShapeCollection&& other) noexcept : m_data(other.m_data), m_size(other.m_size),
                                                                     m_capacity(other.m_capacity) {
    other.m_data = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

void ShapeCollection::swap(ShapeCollection& other) noexcept {
    std::swap(m_data, other.m_data);
    std::swap(m_size, other.m_size);
    std::swap(m_capacity, other.m_capacity);
}

ShapeCollection& ShapeCollection::operator=(ShapeCollection other) {
    swap(other);
    return *this;
}

ShapeCollection::~ShapeCollection() {
    for (std::size_t i = 0; i < m_size; ++i) {
        delete m_data[i];
    }
    delete[] m_data;
    m_data = nullptr;
    m_size = 0;
    m_capacity = 0;
}

Shape3d* ShapeCollection::operator[](std::size_t const index) const {
    if (index >= m_size) throw std::out_of_range("Index out of bounds");
    return m_data[index];
}

void ShapeCollection::append(Shape3d* shape) {
    if (m_size >= m_capacity) {
        m_data = resize_array(m_data, m_capacity);
    }
    m_data[m_size++] = shape;
}

void ShapeCollection::remove(Shape3d const* shape) {
    for (std::size_t i = 0; i < m_size; ++i) {
        if (m_data[i] != shape) {
            continue;
        }

        delete m_data[i];
        for (std::size_t j = i + 1; j < m_size; ++j) {
            m_data[j - 1] = m_data[j];
        }
        --m_size;
        return;
    }
}

[[nodiscard]] std::size_t ShapeCollection::size() const {
    return m_size;
}

[[nodiscard]] double ShapeCollection::metric() const {
    double result = 0;
    for (std::size_t i = 0; i < m_size; ++i) {
        result += m_data[i]->metric();
    }
    return result;
}
