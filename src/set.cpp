#include "set.h"

#include <istream>
#include <ostream>

Set& Set::operator+=(std::size_t element) {
    insert(element);
    return *this;
}

Set& Set::operator-=(std::size_t element) {
    erase(element);
    return *this;
}

Set Set::operator+(std::size_t element) const {
    Set result(*this);
    result.insert(element);
    return result;
}

Set Set::operator-(std::size_t element) const {
    Set result(*this);
    result.erase(element);
    return result;
}

Set& Set::operator+=(const Set& other) {
    bits_ |= other.bits_;
    return *this;
}

Set& Set::operator-=(const Set& other) {
    bits_ &= ~other.bits_;
    return *this;
}

Set& Set::operator*=(const Set& other) {
    bits_ &= other.bits_;
    return *this;
}

Set Set::operator+(const Set& other) const {
    return bits_ | other.bits_;
}

Set Set::operator-(const Set& other) const {
    return bits_ & ~other.bits_;
}

Set Set::operator*(const Set& other) const {
    return bits_ & other.bits_;
}

Set Set::operator-() const {
    return ~bits_;
}

std::ostream& operator<<(std::ostream& out, const Set& set) {
    out << "{ ";
    for (std::size_t element = 0; element < set.get_max_power(); ++element) {
        if (set.is_member(element)) {
            out << element << ' ';
        }
    }
    return out << '}';
}

std::istream& operator>>(std::istream& in, Set& set) {
    int element = 0;
    while (in >> element && element >= 0) {
        const auto index = static_cast<std::size_t>(element);
        if (index < set.get_max_power()) {
            set.insert(index);
        }
    }
    return in;
}
