#pragma once
#include "car.h"
#include "selection.h"

#include <memory>

#include "criteria.h"

class BinaryTree final {
public:
    BinaryTree();

    BinaryTree(BinaryTree const& other) = delete;
    BinaryTree(BinaryTree&& other) noexcept;

    ~BinaryTree();

    BinaryTree& operator=(BinaryTree const& other) = delete;
    BinaryTree& operator=(BinaryTree&& other) noexcept;

    bool insert(Car const& car);
    bool remove(Car const& car);
    [[nodiscard]] std::weak_ptr<Car> find(Car const& car) const;
    [[nodiscard]] Selection select(Criteria const& criteria) const;

    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] std::size_t height() const;

private:
    class Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};
