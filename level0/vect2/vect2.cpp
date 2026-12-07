#include "vect2.hpp"

vect2::vect2(int x, int y) {
    _v[0] = x;
    _v[1] = y;
}

vect2::vect2(const vect2& o) {
    _v[0] = o._v[0];
    _v[1] = o._v[1];
}

vect2& vect2::operator=(const vect2& o) {
    if (this != &o) {
        _v[0] = o._v[0];
        _v[1] = o._v[1];
    }
    return *this;
}

int& vect2::operator[](int i) {
    return _v[i];
}

const int& vect2::operator[](int i) const {
    return _v[i];
}

vect2& vect2::operator++() {
    ++_v[0];
    ++_v[1];
    return *this;
}

vect2 vect2::operator++(int) {
    vect2 tmp(*this);
    ++(*this);
    return tmp;
}

vect2& vect2::operator--() {
    --_v[0];
    --_v[1];
    return *this;
}

vect2 vect2::operator--(int) {
    vect2 tmp(*this);
    --(*this);
    return tmp;
}

vect2& vect2::operator+=(const vect2& o) {
    _v[0] += o._v[0];
    _v[1] += o._v[1];
    return *this;
}

vect2& vect2::operator-=(const vect2& o) {
    _v[0] -= o._v[0];
    _v[1] -= o._v[1];
    return *this;
}

vect2& vect2::operator*=(int s) {
    _v[0] *= s;
    _v[1] *= s;
    return *this;
}

vect2 vect2::operator+(const vect2& o) const {
    return vect2(_v[0] + o._v[0], _v[1] + o._v[1]);
}

vect2 vect2::operator-(const vect2& o) const {
    return vect2(_v[0] - o._v[0], _v[1] - o._v[1]);
}

vect2 vect2::operator*(int s) const {
    return vect2(_v[0] * s, _v[1] * s);
}

vect2 vect2::operator-() const {
    return vect2(-_v[0], -_v[1]);
}

bool vect2::operator==(const vect2& o) const {
    return _v[0] == o._v[0] && _v[1] == o._v[1];
}

bool vect2::operator!=(const vect2& o) const {
    return !(*this == o);
}

vect2 operator*(int s, const vect2& v) {
    return v * s;
}

std::ostream& operator<<(std::ostream& os, const vect2& v) {
    os << "{" << v[0] << ", " << v[1] << "}";
    return os;
}