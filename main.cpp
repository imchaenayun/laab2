#include "Register.h"
#include "Words.h"
#include <sstream>

SIGN input() {
    Text line = ask(L"Фамилия Имя Знак ДД.ММ.ГГГГ");
    std::wistringstream in(line);
    SIGN person;
    if (!(in >> person))
        throw std::invalid_argument("Проверьте поля и формат даты.");
    return person;
}

void command(Register& list, int key) {
    if (key == 1) {
        int i = number(L"Позиция до сортировки", 1, list.size()+1) - 1;
        list.insert(i, input());
        wcout << L"Запись добавлена. Список упорядочен по датам.\n";
    } else if (key == 2) {
        if (!list.size()) wcout << L"Список пуст.\n";
        for (int i = 0; i < list.size(); ++i)
            wcout << i+1 << L". " << list[i] << L'\n';
    } else if (key == 3) {
        int i = number(L"Номер записи", 1, list.size()) - 1;
        wcout << list[i] << L"\nВведите новые данные.\n";
        list.replace(i, input());
        wcout << L"Запись изменена. Проверьте порядок дат.\n";
    } else if (key == 4) {
        list.erase(number(L"Номер записи", 1, list.size()) - 1);
        wcout << L"Запись удалена.\n";
    } else if (key == 5) {
        if (!list.find(ask(L"Фамилия"), wcout))
            wcout << L"Такая фамилия не найдена.\n";
    } else {
        fs::path file(ask(L"Имя файла UTF-8"));
        size_t hits;
        Text word = longest(readText(file), hits);
        if (!hits) wcout << L"В файле нет слов.\n";
        else wcout << L"Самое длинное слово: " << word
                   << L"\nДлина: " << word.size()
                   << L"\nЧисло вхождений: " << hits << L'\n';
    }
}

int main() {
    console();
    Register list;
    while (true) {
        wcout << L"\nSIGN. Записей: " << list.size()
              << L"\n1 Добавить  2 Показать  3 Изменить  4 Удалить"
              << L"\n5 Найти по фамилии  6 Прочитать текст  0 Выход\n";
        try {
            int key = number(L"Команда", 0, 6);
            if (!key) break;
            command(list, key);
        } catch (const std::exception& e) {
            if (!wcin) break;
            error(e);
        }
    }
}
