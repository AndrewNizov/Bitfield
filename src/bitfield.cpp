#include "bitfield.h"

#include <algorithm>
#include <functional>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

BitField::BitField(std::size_t length)
    : words_(length / word_bits + (length % word_bits != 0)), length_(length) {}

BitField::BitField(BitField&& other) noexcept : BitField() {
    *this = std::move(other);
}

BitField& BitField::operator=(const BitField& other) {
    words_ = other.words_;
    length_ = other.length_;
    return *this;
}

BitField& BitField::operator=(BitField&& other) noexcept {
    if (this != &other) {
        words_.clear();
        words_.swap(other.words_);
        length_ = std::exchange(other.length_, 0);
    }
    return *this;
}

std::size_t BitField::get_length() const noexcept {
    return length_;
}

BitField::Word BitField::mask(std::size_t index) noexcept {
    return Word{1} << (index % word_bits);
}

void BitField::check_index(std::size_t index) const {
    if (index >= length_) {
        throw std::out_of_range("Bit index outside the field");
    }
}

void BitField::check_length(const BitField& other) const {
    if (length_ != other.length_) {
        throw std::invalid_argument("Bit fields must have the same length");
    }
}

void BitField::set(std::size_t index) {
    check_index(index);
    words_[index / word_bits] |= mask(index);
}

void BitField::reset(std::size_t index) {
    check_index(index);
    words_[index / word_bits] &= ~mask(index);
}

bool BitField::get(std::size_t index) const {
    check_index(index);
    return (words_[index / word_bits] & mask(index)) != 0;
}

bool BitField::operator==(const BitField& other) const {
    return length_ == other.length_ && words_ == other.words_;
}

BitField BitField::operator~() const {
    BitField result(length_);
    std::transform(words_.begin(), words_.end(), result.words_.begin(), std::bit_not<Word>{});
    const auto used_bits = length_ % word_bits;
    if (used_bits != 0) {
        result.words_.back() &= (Word{1} << used_bits) - 1;
    }
    return result;
}

BitField& BitField::operator&=(const BitField& other) {
    check_length(other);
    std::transform(words_.begin(), words_.end(), other.words_.begin(),
                   words_.begin(), std::bit_and<Word>{});
    return *this;
}

BitField& BitField::operator|=(const BitField& other) {
    check_length(other);
    std::transform(words_.begin(), words_.end(), other.words_.begin(),
                   words_.begin(), std::bit_or<Word>{});
    return *this;
}

BitField BitField::operator&(const BitField& other) const {
    BitField result(*this);
    result &= other;
    return result;
}

BitField BitField::operator|(const BitField& other) const {
    BitField result(*this);
    result |= other;
    return result;
}

std::ostream& operator<<(std::ostream& out, const BitField& field) {
    for (std::size_t index = 0; index < field.length_; ++index) {
        out << (field.get(index) ? '1' : '0');
    }
    return out;
}

std::istream& operator>>(std::istream& in, BitField& field) {
    std::string digits;
    if (!(in >> digits)) {
        return in;
    }
    if (digits.find_first_not_of("01") != std::string::npos) {
        in.setstate(std::ios::failbit);
        return in;
    }
    BitField result(digits.size());
    for (std::size_t index = 0; index < digits.size(); ++index) {
        if (digits[index] == '1') {
            result.set(index);
        }
    }
    field = std::move(result);
    return in;
}
