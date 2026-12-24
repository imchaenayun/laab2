#include "Words.h"
#include <sstream>

static bool letter(wchar_t c) {
    return (c >= L'А' && c <= L'я') || c == L'Ё' || c == L'ё'
        || (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z');
}

Text longest(const Text& text, size_t& hits) {
    std::wistringstream in(text);
    Text line, best, key;
    hits = 0;
    while (std::getline(in, line)) {
        size_t pos = 0;
        while (pos < line.size()) {
            if (!letter(line[pos])) {
                ++pos;
                continue;
            }
            size_t begin = pos;
            while (pos < line.size() && letter(line[pos])) ++pos;
            Text word = line.substr(begin, pos-begin);
            if (word.size() > best.size()) {
                best = word;
                key = lower(word);
                hits = 1;
            } else if (word.size() == best.size() && lower(word) == key) {
                ++hits;
            }
        }
    }
    return best;
}
