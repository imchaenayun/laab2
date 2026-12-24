#pragma once
#include "Input.h"

class SIGN {
    Text surname, name, zodiac;
    int birth[3] = {1, 1, 1};
public:
    SIGN();
    SIGN(const Text& last, const Text& first, const Text& sign,
         int day, int month, int year);
    SIGN(const SIGN& other);
    SIGN& operator=(const SIGN&) = default;
    ~SIGN();
    const Text& getSurname() const;
    const Text& getName() const;
    const Text& getSign() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    void setSurname(const Text& s);
    void setName(const Text& s);
    void setSign(const Text& s);
    void setBirth(int d, int m, int y);
    bool operator<(const SIGN& other) const;
};
std::wistream& operator>>(std::wistream& in, SIGN& person);
std::wostream& operator<<(std::wostream& out, const SIGN& person);
