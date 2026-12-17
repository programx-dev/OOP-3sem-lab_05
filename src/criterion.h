#pragma once

#include "car.h"

class Criterion {
public:
    virtual bool is_satisfy(const Car &obj) const = 0;

    virtual ~Criterion() = default;
};

class CarCriterion : public Criterion {
    int lo_ = 0;
    int hi_ = 0;
    int max_ = 0;

public:
    CarCriterion() {
    }

    CarCriterion(int lo, int hi, int max) : lo_(lo), hi_(hi), max_(max) {
    }

    bool is_satisfy(const Car &obj) const override {
        return lo_ <= obj.volume() && obj.volume() < hi_ &&
               obj.consumption() < max_;
    }
};

class AllCriterion : public Criterion {
public:
    bool is_satisfy(const Car &obj [[maybe_unused]]) const override {
        return true;
    }
};
