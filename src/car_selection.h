#pragma once

#include "car.h"
#include <cstddef>
#include <memory>

class CarSelection {
    std::unique_ptr<std::weak_ptr<Car>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
    void swap(CarSelection &other) noexcept;

public:
    CarSelection();
    CarSelection(const CarSelection &other);
    CarSelection(CarSelection &&other) noexcept;
    CarSelection &operator=(const CarSelection &other);
    CarSelection &operator=(CarSelection &&other) noexcept;
    void push_back(std::weak_ptr<Car> obj);
    std::weak_ptr<Car> operator[](std::size_t index) const;
    std::size_t size() const;
    bool empty() const;
    void clear();
};
