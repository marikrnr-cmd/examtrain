#include "bigint.hpp"
#include <algorithm>
#include <cstdlib>
#include <sstream>

bigint::bigint(unsigned long n) {
    std::ostringstream oss;
    oss << n;
    _s = oss.str();
}

bigint::bigint(const bigint& o) : _s(o._s) {}

bigint& bigint::operator=(const bigint& o) {
    if (this != &o)
        _s = o._s;
    return *this;
}

bigint bigint::operator+(const bigint& o) const {
    std::string res;
    int i = static_cast<int>(_s.size()) - 1;
    int j = static_cast<int>(o._s.size()) - 1;
    int carry = 0;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += _s[i--] - '0';
        if (j >= 0) sum += o._s[j--] - '0';
        res.push_back(static_cast<char>('0' + (sum % 10)));
        carry = sum / 10;
    }
    std::reverse(res.begin(), res.end());
    bigint r;
    r._s = res;
    return r;
}

bigint& bigint::operator+=(const bigint& o) {
    *this = *this + o;
    return *this;
}

bigint& bigint::operator++() {
    return *this += 1;
}

bigint bigint::operator++(int) {
    bigint tmp(*this);
    ++(*this);
    return tmp;
}

bigint bigint::operator<<(const bigint& n) const {
    bigint tmp(*this);
    return tmp <<= n;
}

bigint& bigint::operator<<=(const bigint& n) {
    if (_s != "0")
        _s.append(std::strtoul(n._s.c_str(), NULL, 10), '0');
    return *this;
}

bigint bigint::operator>>(const bigint& n) const {
    bigint tmp(*this);
    return tmp >>= n;
}

bigint& bigint::operator>>=(const bigint& n) {
    if (n._s.size() > 18) {
        _s = "0";
        return *this;
    }
    size_t shift = std::strtoul(n._s.c_str(), NULL, 10);
    if (shift >= _s.size())
        _s = "0";
    else
        _s.erase(_s.size() - shift);
    return *this;
}

bool bigint::operator==(const bigint& o) const { return _s == o._s; }
bool bigint::operator!=(const bigint& o) const { return _s != o._s; }

bool bigint::operator<(const bigint& o) const {
    if (_s.size() != o._s.size())
        return _s.size() < o._s.size();
    return _s < o._s;
}

bool bigint::operator<=(const bigint& o) const { return !(o < *this); }
bool bigint::operator>(const bigint& o) const { return o < *this; }
bool bigint::operator>=(const bigint& o) const { return !(*this < o); }

std::ostream& operator<<(std::ostream& os, const bigint& b) {
    return os << b._s;
}