#include "Register.h"
#include <climits>

Register::Register() : capacity(0) {
    trace(L"Register", L"конструктор без параметров", this);
}

Register::Register(int reserve) : capacity(reserve) {
    if (reserve < 0)
        throw std::invalid_argument(
            "Размер списка не может быть отрицательным.");
    data = std::make_unique<Ptr[]>(capacity);
    trace(L"Register", L"конструктор с параметрами", this);
}

Register::Register(const Register& other) : capacity(other.count) {
    data = std::make_unique<Ptr[]>(capacity);
    for (; count < other.count; ++count)
        data[count] = std::make_unique<SIGN>(other[count]);
    trace(L"Register", L"конструктор копирования", this);
}

Register& Register::operator=(Register other) {
    data.swap(other.data);
    std::swap(count, other.count);
    std::swap(capacity, other.capacity);
    return *this;
}

Register::~Register() {
    trace(L"Register", L"деструктор", this);
}

int Register::size() const { return count; }

void Register::check(int i) const {
    if (i < 0 || i >= count)
        throw std::out_of_range("В списке нет записи с таким номером.");
}

const SIGN& Register::operator[](int i) const {
    check(i);
    return *data[i];
}

void Register::reorder(int i) {
    // Только одна дата может нарушать порядок. Равные даты не меняем.
    while (i > 0 && *data[i] < *data[i-1]) {
        data[i].swap(data[i-1]);
        --i;
    }
    while (i+1 < count && *data[i+1] < *data[i]) {
        data[i].swap(data[i+1]);
        ++i;
    }
}

void Register::insert(int i, const SIGN& value) {
    if (i < 0 || i > count)
        throw std::out_of_range("Такой позиции в списке нет.");
    auto item = std::make_unique<SIGN>(value);
    if (count == capacity) {
        if (capacity > INT_MAX / 2)
            throw std::length_error(
                "Список заполнен. Удалите ненужные записи.");
        int n = capacity ? 2 * capacity : 1;
        auto next = std::make_unique<Ptr[]>(n);
        for (int j = 0; j < count; ++j) next[j] = std::move(data[j]);
        data.swap(next);
        capacity = n;
    }
    for (int j = count; j > i; --j) data[j] = std::move(data[j-1]);
    data[i] = std::move(item);
    ++count;
    reorder(i);
}

void Register::replace(int i, const SIGN& value) {
    check(i);
    data[i] = std::make_unique<SIGN>(value);
    reorder(i);
}

void Register::erase(int i) {
    check(i);
    for (int j = i+1; j < count; ++j) data[j-1] = std::move(data[j]);
    data[--count].reset();
}

int Register::find(const Text& surname, std::wostream& out) const {
    Text key = lower(checked(surname));
    int matches = 0;
    for (int i = 0; i < count; ++i) {
        if (lower(data[i]->getSurname()) == key) {
            out << i+1 << L". " << *data[i] << L'\n';
            ++matches;
        }
    }
    return matches;
}
