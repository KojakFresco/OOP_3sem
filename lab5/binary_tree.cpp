#include "binary_tree.h"

#include "car.h"

#include <memory>

class BinaryTree::Node {
    std::shared_ptr<Car> data_;
    std::unique_ptr<Node> left_ = nullptr;
    std::unique_ptr<Node> right_ = nullptr;

public:
    Node(Car const& value) : data_(std::make_shared<Car>(value)) {}

    bool insert(Car const& car) {
        if (*data_ == car) {
            return false;
        }

        if (car < *data_) {
            if (left_ == nullptr) {
                left_ = std::make_unique<Node>(car);
                return true;
            }
            return left_->insert(car);
        } else {
            if (right_ == nullptr) {
                right_ = std::make_unique<Node>(car);
                return true;
            }
            return right_->insert(car);
        }
    }

    static std::unique_ptr<Node> remove(std::unique_ptr<Node> node, Car const& car, bool& is_removed) {
        if (node == nullptr) {
            is_removed = false;
            return nullptr;
        }

        if (car < *node->data_) {
            node->left_ = remove(std::move(node->left_), car, is_removed);
            return node;
        }

        if (*node->data_ < car) {
            node->right_ = remove(std::move(node->right_), car, is_removed);
            return node;
        }

        is_removed = true;

        if (node->left_ == nullptr) {
            return std::move(node->right_);
        }
        if (node->right_ == nullptr) {
            return std::move(node->left_);
        }

        Node* next = node->right_.get();
        while (next->left_ != nullptr) {
            next = next->left_.get();
        }

        node->data_.swap(next->data_);

        bool dummy = false;
        node->right_ = remove(std::move(node->right_), car, dummy);

        return node;
    }

    [[nodiscard]] std::weak_ptr<Car> find(Car const& car) const {
        if (car == *data_) {
            return data_;
        }

        if (*data_ < car) {
            if (right_ == nullptr) {
                return {};
            }
            return right_->find(car);
        } else {
            if (left_ == nullptr) {
                return {};
            }
            return left_->find(car);
        }
    }

    void select(Criteria const& criteria, Selection& selection) const {
        if (left_ != nullptr) {
            left_->select(criteria, selection);
        }

        if (criteria.check(*data_)) {
            selection.append(data_);
        }

        if (right_ != nullptr) {
            right_->select(criteria, selection);
        }
    }

    [[nodiscard]] std::size_t height() const {
        std::size_t const left = left_ ? left_->height() : 0;
        std::size_t const right = right_ ? right_->height() : 0;

        return std::max(left, right) + 1;
    }
};

BinaryTree::BinaryTree() = default;

BinaryTree::BinaryTree(BinaryTree&& other) noexcept {
    root_ = std::move(other.root_);
    size_ = other.size_;
    other.size_ = 0;
}

BinaryTree::~BinaryTree() = default;

BinaryTree& BinaryTree::operator=(BinaryTree&& other) noexcept {
    root_ = std::move(other.root_);
    size_ = other.size_;
    other.size_ = 0;
    return *this;
}

bool BinaryTree::insert(Car const& car) {
    if (root_ == nullptr) {
        root_ = std::make_unique<Node>(car);
        ++size_;
        return true;
    }
    if (root_->insert(car)) {
        ++size_;
        return true;
    }
    return false;
}

bool BinaryTree::remove(Car const& car) {
    bool is_removed = false;
    root_ = Node::remove(std::move(root_), car, is_removed);
    if (is_removed) {
        --size_;
    }
    return is_removed;
}

std::weak_ptr<Car> BinaryTree::find(Car const& car) const {
    if (root_ == nullptr) {
        return {};
    }
    return root_->find(car);
}

Selection BinaryTree::select(Criteria const& criteria) const {
    Selection selection;
    if (root_ != nullptr) root_->select(criteria, selection);
    return selection;
}

std::size_t BinaryTree::size() const {
    return size_;
}

std::size_t BinaryTree::height() const {
    if (root_ == nullptr) {
        return 0;
    }
    return root_->height();
}
