#pragma once
#include "SIGN.h"
#include <memory>

class Register {
    using Ptr = std::unique_ptr<SIGN>;
    std::unique_ptr<Ptr[]> data;
    int count = 0, capacity;
    void reorder(int index);
    void check(int index) const;
public:
    Register();
    explicit Register(int reserve);
    Register(const Register& other);
    Register& operator=(Register other);
    ~Register();
    int size() const;
    const SIGN& operator[](int i) const;
    void insert(int index, const SIGN& value);
    void replace(int index, const SIGN& value);
    void erase(int index);
    int find(const Text& surname, std::wostream& out) const;
};
