#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <iostream>
#include <string>

class bigint {
private:
    std::string _s;

public:
    bigint(unsigned long n = 0);
    bigint(const bigint& o);
    bigint& operator=(const bigint& o);

    bigint operator+(const bigint& o) const;
    bigint& operator+=(const bigint& o);
    bigint& operator++();
    bigint operator++(int);

    bigint operator<<(const bigint& n) const;
    bigint& operator<<=(const bigint& n);
    bigint operator>>(const bigint& n) const;
    bigint& operator>>=(const bigint& n);

    bool operator==(const bigint& o) const;
    bool operator!=(const bigint& o) const;
    bool operator<(const bigint& o) const;
    bool operator<=(const bigint& o) const;
    bool operator>(const bigint& o) const;
    bool operator>=(const bigint& o) const;

    friend std::ostream& operator<<(std::ostream& os, const bigint& b);
};

#endif