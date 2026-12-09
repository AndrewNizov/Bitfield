#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <vector>

class BitField {
public:
    explicit BitField(std::size_t length = 0);
    BitField(const BitField&) = default;
    BitField(BitField&& other) noexcept;
    BitField& operator=(const BitField& other);
    BitField& operator=(BitField&& other) noexcept;

    std::size_t get_length() const noexcept;
    void set(std::size_t index);
    void reset(std::size_t index);
    bool get(std::size_t index) const;

    bool operator==(const BitField& other) const;
    bool operator!=(const BitField& other) const { return !(*this == other); }
    BitField operator~() const;
    BitField operator&(const BitField& other) const;
    BitField operator|(const BitField& other) const;
    BitField& operator&=(const BitField& other);
    BitField& operator|=(const BitField& other);

    friend std::ostream& operator<<(std::ostream& out, const BitField& field);
    friend std::istream& operator>>(std::istream& in, BitField& field);

private:
    using Word = std::uint64_t;
    static constexpr std::size_t word_bits = 64;

    std::vector<Word> words_;
    std::size_t length_;

    static Word mask(std::size_t index) noexcept;
    void check_index(std::size_t index) const;
    void check_length(const BitField& other) const;
};
