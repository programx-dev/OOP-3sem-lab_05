#include "tree.h"
#include <algorithm>
#include <utility>

struct BST::Node {
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    std::shared_ptr<Car> data;
};

BST::BST() = default;

BST::~BST() = default;

void BST::swap(BST &other) noexcept {
    using std::swap;
    swap(root_, other.root_);
    swap(size_, other.size_);
}

void BST::select_(Node *node, const Criterion &criterion,
                  CarSelection &arr) const {
    if (node == nullptr) {
        return;
    }

    select_(node->left.get(), criterion, arr);
    if (criterion.is_satisfy(*node->data)) {
        arr.push_back(node->data);
    }
    select_(node->right.get(), criterion, arr);
}

std::unique_ptr<BST::Node> &BST::find_candidate(int volume) {
    std::unique_ptr<Node> *candidate = &root_;

    while (*candidate) {
        if (volume == (*candidate)->data->volume()) {
            break;
        }
        if (volume < (*candidate)->data->volume()) {
            candidate = &(*candidate)->left;
        } else {
            candidate = &(*candidate)->right;
        }
    }
    return *candidate;
}

std::size_t BST::eval_height(const Node *node) const {
    if (!node) {
        return 0;
    }

    return 1 + std::max(eval_height(node->left.get()),
                        eval_height(node->right.get()));
}

BST::BST(BST &&other) noexcept {
    swap(other);
}

BST &BST::operator=(BST &&other) noexcept {
    if (this != &other) {
        swap(other);
        other.root_.reset();
        other.size_ = 0;
    }
    return *this;
}

std::size_t BST::size() const {
    return size_;
}

std::weak_ptr<Car> BST::find(const Car &key) const {
    Node *node = root_.get();

    while (node) {
        if (*node->data == key) {
            return node->data;
        }
        if (key < *node->data) {
            node = node->left.get();
        } else {
            node = node->right.get();
        }
    }

    return std::weak_ptr<Car>();
}

CarSelection BST::select(const Criterion &criterion) const {
    CarSelection arr;
    select_(root_.get(), criterion, arr);
    return arr;
}

bool BST::insert(const char *brand, const char *model, int volume,
                 int consumption) {
    std::unique_ptr<Node> &candidate = find_candidate(volume);

    if (candidate) {
        return false;
    }

    auto node = std::make_unique<Node>();
    node->data = std::make_shared<Car>(brand, model, volume, consumption);
    candidate = std::move(node);
    ++size_;
    return true;
}

bool BST::remove(const Car &key) {
    std::unique_ptr<Node> &candidate = find_candidate(key.volume());
    if (!candidate) {
        return false;
    }
    if (candidate->left && candidate->right) {
        std::unique_ptr<Node> *successor = &candidate->right;

        while ((*successor)->left) {
            successor = &(*successor)->left;
        }
        candidate->data = std::move((*successor)->data);
        auto child = std::move((*successor)->right);
        *successor = std::move(child);
    } else {
        auto child = candidate->left ? std::move(candidate->left)
                                     : std::move(candidate->right);
        candidate = std::move(child);
    }
    --size_;
    return true;
}

std::size_t BST::height() const {
    return eval_height(root_.get());
}

void BST::reverse_select_(Node *node, const Criterion &criterion,
                          CarSelection &arr) const {
    if (node == nullptr) {
        return;
    }

    reverse_select_(node->right.get(), criterion, arr);
    if (criterion.is_satisfy(*node->data)) {
        arr.push_back(node->data);
    }
    reverse_select_(node->left.get(), criterion, arr);
}

CarSelection BST::reverse_select(const Criterion &criterion) const {
    CarSelection arr;
    reverse_select_(root_.get(), criterion, arr);
    return arr;
}
