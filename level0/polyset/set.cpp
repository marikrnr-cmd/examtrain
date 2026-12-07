#include "set.hpp"
#include <cstddef>

set::set() : _bag(NULL) {}

set::set(searchable_bag &bag) : _bag(&bag) {}

set::set(const set &other) : _bag(other._bag) {}

set &set::operator=(const set &other) {
    if (this != &other)
        _bag = other._bag;
    return *this;
}

set::~set() {}

void set::insert(int val) {
    if (_bag && !_bag->has(val))
        _bag->insert(val);
}

void set::insert(int *arr, int size) {
    for (int i = 0; i < size; i++)
        insert(arr[i]);
}

bool set::has(int val) const {
    return _bag ? _bag->has(val) : false;
}

void set::print() const {
    if (_bag)
        _bag->print();
}

void set::clear() {
    if (_bag)
        _bag->clear();
}

searchable_bag &set::get_bag() {
    return *_bag;
}

const searchable_bag &set::get_bag() const {
    return *_bag;
}