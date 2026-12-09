#include "sieve.h"

#include <limits>
#include <stdexcept>

Set primes_up_to(std::size_t limit) {
    if (limit == std::numeric_limits<std::size_t>::max()) {
        throw std::length_error("The inclusive limit is too large");
    }

    Set primes = -Set(limit + 1);
    primes.erase(0);
    if (limit >= 1) {
        primes.erase(1);
    }

    for (std::size_t factor = 2; factor <= limit / factor; ++factor) {
        if (!primes.is_member(factor)) {
            continue;
        }
        for (std::size_t multiple = factor * factor; ; multiple += factor) {
            primes.erase(multiple);
            if (limit - multiple < factor) {
                break;
            }
        }
    }
    return primes;
}
