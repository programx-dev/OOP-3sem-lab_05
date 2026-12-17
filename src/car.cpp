#include "car.h"
#include <cstring>
#include <ostream>

std::unique_ptr<char[]> Car::copy_text(const char *text) {
    std::size_t size = strlen(text) + 1;
    auto copy = std::make_unique<char[]>(size);
    std::memcpy(copy.get(), text, size);
    return copy;
}

Car::Car() {
    ++alive_cnt_;
}

Car::Car(const char *brand, const char *model, int volume, int consumption)
    : brand_(copy_text(brand)), model_(copy_text(model)), volume_(volume),
      consumption_(consumption) {
    ++alive_cnt_;
}

Car::Car(int volume) : Car("", "", volume, 0) {
}

Car::~Car() {
    --alive_cnt_;
}

std::size_t Car::alive_cnt() noexcept {
    return alive_cnt_;
}

bool Car::operator<(const Car &other) const {
    return volume_ < other.volume_;
}

bool Car::operator==(const Car &other) const {
    return volume_ == other.volume_;
}

int Car::volume() const {
    return volume_;
}

int Car::consumption() const {
    return consumption_;
}

std::ostream &operator<<(std::ostream &out, const Car &car) {
    return out << (car.brand_ ? car.brand_.get() : "") << ' '
               << (car.model_ ? car.model_.get() : "") << ' ' << car.volume_
               << ' ' << car.consumption_;
}
