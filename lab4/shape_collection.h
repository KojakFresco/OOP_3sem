#pragma once
#include "shape3d.h"

class ShapeCollection {
    Shape3d** m_data = nullptr;
    std::size_t m_size = 0;
    std::size_t m_capacity = 0;

public:
    ShapeCollection() = default;

    ShapeCollection(ShapeCollection const&);

    ShapeCollection(ShapeCollection&&) noexcept;

    void swap(ShapeCollection&) noexcept;
    ShapeCollection& operator=(ShapeCollection);

    virtual ~ShapeCollection();

    Shape3d* operator[](std::size_t index) const;

    void append(Shape3d*);

    void remove(Shape3d const*);

    [[nodiscard]] std::size_t size() const;

    [[nodiscard]] double metric() const;
};
