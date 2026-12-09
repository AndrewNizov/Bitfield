#include "sieve.h"

#include <charconv>
#include <exception>
#include <iostream>
#include <string>
#include <system_error>

int main() {
    std::cout << "Upper limit for the prime search: ";
    std::string input;
    if (!(std::cin >> input)) {
        std::cerr << "Expected a non-negative integer.\n";
        return 1;
    }

    const char* first = input.data();
    const char* last = first + input.size();
    if (*first == '+') {
        ++first;
    }
    std::size_t limit = 0;
    const auto parsed = std::from_chars(first, last, limit);
    if (parsed.ec != std::errc{} || parsed.ptr != last) {
        std::cerr << "Expected a non-negative integer that fits in size_t.\n";
        return 1;
    }

    try {
        std::cout << primes_up_to(limit) << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Unable to build the sieve: " << error.what() << '\n';
        return 1;
    }
}
