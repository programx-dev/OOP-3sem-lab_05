#include "car_selection.h"
#include <utility>

void CarSelection::swap(CarSelection &other) noexcept {
    using std::swap;
    swap(data_, other.data_);
    swap(size_, other.size_);
    swap(capacity_, other.capacity_);
}

CarSelection::CarSelection() = default;

CarSelection::CarSelection(const CarSelection &other) {
    data_ = std::make_unique<std::weak_ptr<Car>[]>(other.capacity_);
    size_ = other.size_;
    capacity_ = other.capacity_;

    for (std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

CarSelection::CarSelection(CarSelection &&other) noexcept {
    swap(other);
}

CarSelection &CarSelection::operator=(const CarSelection &other) {
    if (this != &other) {
        CarSelection tmp(other);
        swap(tmp);
    }
    return *this;
}

CarSelection &CarSelection::operator=(CarSelection &&other) noexcept {
    if (this != &other) {
        swap(other);
        other.clear();
    }
    return *this;
}

void CarSelection::push_back(std::weak_ptr<Car> obj) {
    if (size_ == capacity_) {
        std::size_t capacity = capacity_ == 0 ? 4 : capacity_ * 2;
        auto tmp = std::make_unique<std::weak_ptr<Car>[]>(capacity);
        capacity_ = capacity;
        for (std::size_t i = 0; i < size_; ++i) {
            tmp[i] = data_[i];
        }
        data_ = std::move(tmp);
    }
    data_[size_++] = obj;
}

std::weak_ptr<Car> CarSelection::operator[](std::size_t index) const {
    return data_[index];
}

std::size_t CarSelection::size() const {
    return size_;
}

bool CarSelection::empty() const {
    return size_ == 0;
}

void CarSelection::clear() {
    data_.reset();
    size_ = 0;
    capacity_ = 0;
}
