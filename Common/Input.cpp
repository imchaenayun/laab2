#include "Input.h"
#include <fstream>
#include <sstream>
#include <locale>
#include <cstdio>
#include <climits>
#include <cstdint>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#else
#include <codecvt>
#endif

#ifdef _WIN32
static void checkFileSize(std::uintmax_t bytes) {
    if (bytes > INT_MAX)
        throw std::length_error(
            "Файл слишком большой. Выберите файл меньше 2 ГБ.");
}

static void checkTextLength(size_t length) {
    if (length > INT_MAX)
        throw std::length_error(
            "Текст слишком длинный. Сократите его и попробуйте снова.");
}
#endif

static Text decode(const std::string& raw) {
    if (raw.empty()) return {};
#ifdef _WIN32
    checkFileSize(raw.size());
    int n = static_cast<int>(raw.size());
    Text s(n, L' ');
    int len = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                                  raw.data(), n, s.data(), n);
    if (!len)
        throw std::range_error("Не удалось прочитать текст в UTF-8.");
    s.resize(len);
    return s;
#else
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    auto s = conv.from_bytes(raw);
    if (conv.converted() != raw.size())
        throw std::range_error("Не удалось прочитать текст в UTF-8.");
    return s;
#endif
}

static std::string encode(const Text& s) {
    if (s.empty()) return {};
#ifdef _WIN32
    checkTextLength(s.size());
    int n = static_cast<int>(s.size());
    int len = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                                  s.data(), n, nullptr, 0, nullptr, nullptr);
    if (!len)
        throw std::range_error("Не удалось сохранить текст в UTF-8.");
    std::string bytes(len, ' ');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS,
                            s.data(), n, bytes.data(), len, nullptr, nullptr))
        throw std::range_error("Не удалось сохранить текст в UTF-8.");
    return bytes;
#else
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(s);
#endif
}

void console() {
#ifdef _WIN32
    for (FILE* f : {stdin, stdout}) {
        int fd = _fileno(f);
        _setmode(fd, _isatty(fd) ? _O_U16TEXT : _O_U8TEXT);
    }
#else
    std::locale::global(std::locale(""));
    wcin.imbue(std::locale());
    wcout.imbue(std::locale());
#endif
}

void trace(const wchar_t* type, const wchar_t* action, const void* p) {
    wcout << L"[" << type << L" " << p << L"] " << action << L'\n';
}

Text trim(const Text& s) {
    const auto a = s.find_first_not_of(L" \t\r\n");
    if (a == Text::npos) return L"";
    return s.substr(a, s.find_last_not_of(L" \t\r\n") - a + 1);
}

Text checked(const Text& s) {
    Text t = trim(s);
    if (t.empty())
        throw std::invalid_argument("Заполните это поле.");
    if (t.find_first_of(L"\r\n") != Text::npos)
        throw std::invalid_argument(
            "Введите весь текст в одну строку.");
    return t;
}

Text ask(const Text& label) {
    wcout << label << L"> " << std::flush;
    Text line;
    if (!std::getline(wcin, line))
        throw std::ios_base::failure("Конец ввода");
    return checked(line);
}

int parseInt(const Text& s, int low, int high) {
    int value;
    std::wistringstream in(s);
    if (!(in >> value) || !(in >> std::ws).eof()
        || value < low || value > high) {
        if (low == 1 && high == INT_MAX)
            throw std::invalid_argument(
                "Введите целое число больше нуля.");
        if (low == high)
            throw std::invalid_argument(
                "Введите " + std::to_string(low) + ".");
        throw std::invalid_argument("Введите целое число от " +
            std::to_string(low) + " до " + std::to_string(high) + ".");
    }
    return value;
}

int number(const Text& label, int low, int high) {
    if (high < low) throw std::out_of_range("Список пуст.");
    Text range = low == high ? std::to_wstring(low)
        : L"от " + std::to_wstring(low) + L" до " + std::to_wstring(high);
    return parseInt(ask(label + L" (" + range + L")"), low, high);
}

Text lower(Text s) {
    for (auto& ch : s) {
        if (ch == L'Ё') ch = L'ё';
        else if ((ch >= L'А' && ch <= L'Я') ||
                 (ch >= L'A' && ch <= L'Z')) ch += 32;
    }
    return s;
}

Text readText(const fs::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in || !fs::is_regular_file(path))
        throw std::runtime_error(
            "Не удалось открыть файл. Проверьте путь.");
#ifdef _WIN32
    checkFileSize(fs::file_size(path));
#endif
    std::ostringstream bytes;
    bytes << in.rdbuf();
    if (in.bad())
        throw std::runtime_error("Не удалось прочитать файл.");
    auto raw = bytes.str();
    if (raw.compare(0, 3, "\xef\xbb\xbf") == 0) raw.erase(0, 3);
    try {
        return decode(raw);
    } catch (const std::range_error&) {}
    throw std::runtime_error(
        "Сохраните файл в кодировке UTF-8 и откройте его снова.");
}

void writeText(const fs::path& path, const Text& data) {
    auto bytes = encode(data);
    std::ofstream out(path, std::ios::binary);
    if (!out)
        throw std::runtime_error(
            "Не удалось сохранить файл. Проверьте путь и "
            "права на запись.");
    out << bytes;
    out.close();
    if (!out)
        throw std::runtime_error("Не удалось записать файл целиком.");
}

void error(const std::exception& e) {
    try {
        auto message = decode(e.what());
        wcout << L'\n' << message << L'\n';
    } catch (const std::range_error&) {
        wcout << L"\nНе удалось выполнить команду.\n";
    }
}
