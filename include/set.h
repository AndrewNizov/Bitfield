#pragma once

#include "bitfield.h"

class Set {
public:
    explicit Set(std::size_t capacity = 0) : bits_(capacity) {}
    Set(const BitField& bits) : bits_(bits) {}
    operator BitField() const { return bits_; }

    std::size_t get_max_power() const { return bits_.get_length(); }
    void insert(std::size_t element) { bits_.set(element); }
    void erase(std::size_t element) { bits_.reset(element); }
    bool is_member(std::size_t element) const { return bits_.get(element); }

    bool operator==(const Set& other) const { return bits_ == other.bits_; }
    bool operator!=(const Set& other) const { return !(*this == other); }

    Set& operator+=(std::size_t element);
    Set& operator-=(std::size_t element);
    Set operator+(std::size_t element) const;
    Set operator-(std::size_t element) const;

    Set& operator+=(const Set& other);
    Set& operator-=(const Set& other);
    Set& operator*=(const Set& other);
    Set operator+(const Set& other) const;
    Set operator-(const Set& other) const;
    Set operator*(const Set& other) const;
    Set operator-() const;

    friend std::ostream& operator<<(std::ostream& out, const Set& set);
    friend std::istream& operator>>(std::istream& in, Set& set);

private:
    BitField bits_;
};
