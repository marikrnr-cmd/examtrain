#ifndef VECT2_HPP
#define VECT2_HPP

#include <iostream>

class vect2 {
private:
    int _v[2];

public:
    vect2(int x = 0, int y = 0);
    vect2(const vect2& o);
    vect2& operator=(const vect2& o);

    int& operator[](int i);
    const int& operator[](int i) const;

    vect2& operator++();
    vect2 operator++(int);
    vect2& operator--();
    vect2 operator--(int);

    vect2& operator+=(const vect2& o);
    vect2& operator-=(const vect2& o);
    vect2& operator*=(int s);

    vect2 operator+(const vect2& o) const;
    vect2 operator-(const vect2& o) const;
    vect2 operator*(int s) const;
    vect2 operator-() const;

    bool operator==(const vect2& o) const;
    bool operator!=(const vect2& o) const;
};

vect2 operator*(int s, const vect2& v);
std::ostream& operator<<(std::ostream& os, const vect2& v);

#endif