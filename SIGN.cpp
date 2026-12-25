#include "SIGN.h"
#include <iomanip>
#include <sstream>

SIGN::SIGN() {
    trace(L"SIGN", L"конструктор без параметров", this);
}

SIGN::SIGN(const Text& last, const Text& first, const Text& sign,
           int day, int month, int year) {
    setSurname(last);
    setName(first);
    setSign(sign);
    setBirth(day, month, year);
    trace(L"SIGN", L"конструктор с параметрами", this);
}

SIGN::SIGN(const SIGN& other)
    : surname(other.surname), name(other.name), zodiac(other.zodiac),
      birth{other.birth[0], other.birth[1], other.birth[2]} {
    trace(L"SIGN", L"конструктор копирования", this);
}

SIGN::~SIGN() { trace(L"SIGN", L"деструктор", this); }

const Text& SIGN::getSurname() const { return surname; }
const Text& SIGN::getName() const { return name; }
const Text& SIGN::getSign() const { return zodiac; }
int SIGN::getDay() const { return birth[0]; }
int SIGN::getMonth() const { return birth[1]; }
int SIGN::getYear() const { return birth[2]; }
void SIGN::setSurname(const Text& s) { surname = checked(s); }
void SIGN::setName(const Text& s) { name = checked(s); }

void SIGN::setSign(const Text& s) {
    const wchar_t* signs[] = {
        L"Овен", L"Телец", L"Близнецы", L"Рак", L"Лев", L"Дева",
        L"Весы", L"Скорпион", L"Стрелец", L"Козерог", L"Водолей", L"Рыбы"
    };
    for (auto item : signs) {
        if (lower(checked(s)) == lower(item)) {
            zodiac = item;
            return;
        }
    }
    throw std::invalid_argument("Проверьте название знака зодиака.");
}

void SIGN::setBirth(int d, int m, int y) {
    bool leap = y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
    int days[] = {31, 28+leap, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y < 1 || y > 9999 || m < 1 || m > 12 || d < 1 || d > days[m-1])
        throw std::invalid_argument(
            "Такой даты нет. Проверьте день, месяц и год.");
    birth[0] = d;
    birth[1] = m;
    birth[2] = y;
}

bool SIGN::operator<(const SIGN& other) const {
    // Год, затем месяц, затем день.
    for (int i = 2; i >= 0; --i)
        if (birth[i] != other.birth[i]) return birth[i] < other.birth[i];
    return false;
}

std::wistream& operator>>(std::wistream& in, SIGN& person) {
    Text line, last, first, sign;
    if (!std::getline(in, line)) return in;
    std::wistringstream row(line);
    int d, m, y;
    wchar_t dot1, dot2;
    if (!(row >> last >> first >> sign >> d >> dot1 >> m >> dot2 >> y)
        || dot1 != L'.' || dot2 != L'.' || !(row >> std::ws).eof()) {
        in.setstate(std::ios::failbit);
        return in;
    }
    person = SIGN(last, first, sign, d, m, y);
    return in;
}

std::wostream& operator<<(std::wostream& out, const SIGN& person) {
    auto old = out.fill(L'0');
    out << person.getSurname() << L' ' << person.getName() << L' '
        << person.getSign() << L' ' << std::setw(2) << person.getDay()
        << L'.' << std::setw(2) << person.getMonth()
        << L'.' << std::setw(4) << person.getYear();
    out.fill(old);
    return out;
}
