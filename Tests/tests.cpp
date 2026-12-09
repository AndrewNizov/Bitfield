#include "sieve.h"

#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <stdexcept>

#include <utility>

namespace {

TEST(BitFieldTest, OperationsAndCopy) {
    BitField bits(130);
    BitField other(130);
    for (const auto index : {0u, 31u, 32u, 63u, 64u, 127u, 129u}) {
        bits.set(index);
        EXPECT_TRUE(bits.get(index)) << "set failed";
    }
    bits.reset(32);
    other.set(64);
    other.set(128);
    EXPECT_TRUE(!bits.get(32)) << "reset failed";
    EXPECT_TRUE((bits & other).get(64) && !(bits & other).get(63)) << "intersection";
    EXPECT_TRUE((bits | other).get(128) && (bits | other).get(129)) << "union";
    EXPECT_TRUE((bits & ~bits) == BitField(130)) << "intersection with complement";
    EXPECT_TRUE(~~bits == bits && ~BitField() == BitField()) << "complement";
    EXPECT_TRUE(~~BitField(64) == BitField(64)) << "word-aligned complement";

    BitField copy = bits;
    copy.reset(129);
    EXPECT_TRUE(copy != bits && bits.get(129)) << "independent copy";
    copy = bits;
    EXPECT_TRUE(copy == bits) << "copy assignment";
    BitField moved(std::move(copy));
    EXPECT_TRUE(moved == bits && copy == BitField()) << "move construction";
    copy = std::move(moved);
    EXPECT_TRUE(copy == bits && moved == BitField()) << "move assignment";

    EXPECT_THROW(bits.get(130), std::out_of_range);
    EXPECT_THROW(bits.set(130), std::out_of_range);
    EXPECT_THROW(bits.reset(130), std::out_of_range);
    EXPECT_THROW(bits &= BitField(129), std::invalid_argument);
    EXPECT_THROW(bits |= BitField(129), std::invalid_argument);
    EXPECT_TRUE(bits == copy) << "failed operation changed bits";
}

TEST(SetTest, Operations) {
    Set a(5);
    Set b(5);
    a += 1;
    a.insert(4);
    b += 2;
    b += 4;

    Set expected = Set(5) + 1 + 2 + 4;
    EXPECT_TRUE(a + b == expected) << "set union";
    EXPECT_TRUE(a * b == Set(5) + 4) << "set intersection";
    EXPECT_TRUE(a - b == Set(5) + 1) << "set difference";
    EXPECT_TRUE(-a == Set(5) + 0 + 2 + 3) << "set complement";
    EXPECT_TRUE(a - 4 == Set(5) + 1) << "element subtraction";
    EXPECT_TRUE(Set(static_cast<BitField>(a)) == a && a.get_max_power() == 5) << "conversion";
    EXPECT_TRUE(Set(5) != Set(6)) << "universe is part of set equality";

    a += b;
    EXPECT_TRUE(a == expected) << "compound union";
    a *= b;
    EXPECT_TRUE(a == b) << "compound intersection";
    a -= a;
    EXPECT_TRUE(a == Set(5)) << "self subtraction";
    b.erase(4);
    b -= 2;
    EXPECT_TRUE(b == Set(5)) << "element removal";

    EXPECT_THROW(a.insert(5), std::out_of_range);
    EXPECT_THROW(a.erase(5), std::out_of_range);
    EXPECT_THROW(a.is_member(5), std::out_of_range);
    EXPECT_THROW(a += Set(4), std::invalid_argument);
    EXPECT_THROW(a *= Set(4), std::invalid_argument);
    EXPECT_THROW(a -= Set(4), std::invalid_argument);
}

TEST(StreamTest, InputAndOutput) {
    std::istringstream input("10100 012");
    BitField field(2);
    input >> field;
    std::ostringstream bits;
    bits << field;
    EXPECT_TRUE(bits.str() == "10100" && field.get_length() == 5 && field.get(0)) << "bit stream";
    const BitField previous = field;
    input >> field;
    EXPECT_TRUE(input.fail() && previous == field) << "invalid bit input";

    Set set = Set(6) + 0;
    std::istringstream elements("3 9 1 3 -1 4");
    elements >> set;
    std::ostringstream output;
    output << set;
    int next = -1;
    elements >> next;
    EXPECT_TRUE(output.str() == "{ 0 1 3 }" && next == 4) << "set stream";
}

bool trial_prime(std::size_t number) {
    if (number < 2) {
        return false;
    }
    for (std::size_t divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;
}

TEST(SieveTest, MatchesTrialDivision) {
    for (const std::size_t limit : {0, 1, 2, 30, 49, 63, 64, 127, 10000}) {
        const auto result = primes_up_to(limit);
        EXPECT_TRUE(result.get_max_power() == limit + 1) << "inclusive universe";
        for (std::size_t number = 0; number <= limit; ++number) {
            EXPECT_TRUE(result.is_member(number) == trial_prime(number)) << "incorrect primality";
        }
    }
    EXPECT_THROW(primes_up_to(std::numeric_limits<std::size_t>::max()), std::length_error);
}

}  // namespace


