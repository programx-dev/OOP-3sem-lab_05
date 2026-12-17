#pragma once

#include <cstddef>
#include <memory>
#include <iosfwd>

class Car {
    inline static std::size_t alive_cnt_ = 0;
    std::unique_ptr<char[]> brand_;
    std::unique_ptr<char[]> model_;
    int volume_ = 0;
    int consumption_ = 0;
    std::unique_ptr<char[]> copy_text(const char *text);

public:
    Car();
    explicit Car(int volume);
    Car(const char *brand, const char *model, int volume, int consumption);
    ~Car();
    static std::size_t alive_cnt() noexcept;
    bool operator<(const Car &other) const;
    bool operator==(const Car &other) const;
    int volume() const;
    int consumption() const;
    friend std::ostream &operator<<(std::ostream &out, const Car &car);
};
