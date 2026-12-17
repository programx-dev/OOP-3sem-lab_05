#pragma once

#include "car_selection.h"
#include "criterion.h"
#include <cstddef>
#include <memory>

class BST {

    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
    void swap(BST &other) noexcept;
    void select_(Node *node, const Criterion &criterion,
                 CarSelection &arr) const;
    void reverse_select_(Node *node, const Criterion &criterion,
                         CarSelection &arr) const;
    std::unique_ptr<Node> &find_candidate(int volume);
    std::size_t eval_height(const Node *node) const;

public:
    BST();
    ~BST();
    BST(const BST &other) = delete;
    BST(BST &&other) noexcept;
    BST &operator=(const BST &other) = delete;
    BST &operator=(BST &&other) noexcept;
    std::size_t size() const;
    std::weak_ptr<Car> find(const Car &key) const;
    CarSelection select(const Criterion &criterion) const;
    CarSelection reverse_select(const Criterion &criterion) const;
    bool insert(const char *brand, const char *model, int volume,
                int consumption);
    bool remove(const Car &key);
    std::size_t height() const;
};
