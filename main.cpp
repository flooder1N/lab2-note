#include <iostream>
#include <sstream>
#include <string>
#include <new>

#include "Exceptions.h"
#include "Utils.h"
#include "Note.h"
#include "NoteList.h"
#include "VowelText.h"
#include "TextList.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

static void printPart1Menu() {
    cout << "\n===== Часть 1. Записи NOTE (стандартные потоки) =====\n"
        << "1. Показать все записи\n"
        << "2. Добавить запись (в алфавитном порядке)\n"
        << "3. Добавить запись в конец списка\n"
        << "4. Добавить запись на выбранную позицию\n"
        << "5. Редактировать запись\n"
        << "6. Удалить запись\n"
        << "7. Отсортировать список по алфавиту\n"
        << "8. Показать людей, родившихся в заданном месяце\n"
        << "0. Назад в главное меню\n";
}

static void addNote(NoteList& list, int mode) {
    // mode: 0 — по алфавиту, 1 — в конец, 2 — на позицию
    int pos = 0;
    if (mode == 2) {
        cout << "Сейчас записей: " << list.size() << ".\n";
        pos = readInt("Номер позиции для новой записи: ", 1, list.size() + 1) - 1;
    }
    cout << "Введите данные новой записи:\n";
    NOTE tmp;
    cin >> tmp;
    if (mode == 0) list.insertSorted(tmp);
    else if (mode == 1) list.add(tmp);
    else list.insertAt(pos, tmp);
    cout << "Запись добавлена.\n";
}

static void editNote(NoteList& list) {
    if (list.size() == 0) throw EmptyListException("Список пуст — редактировать нечего");
    cout << list;
    int n = readInt("Номер редактируемой записи: ", 1, list.size()) - 1;
    NOTE& note = list[n];

    cout << "Что изменить?\n"
        << "1. Фамилию\n2. Имя\n3. Телефон\n4. Дату рождения\n5. Всю запись целиком\n0. Отмена\n";
    int field = readInt("Ваш выбор: ", 0, 5);
    if (field == 0) return;

    if (field >= 1 && field <= 3) {
        const char* prompts[3] = { "Новая фамилия: ", "Новое имя: ", "Новый телефон: " };
        for (;;) {
            char* s = readText(prompts[field - 1]);
            try {
                if (field == 1) note.setSurname(s);
                else if (field == 2) note.setName(s);
                else note.setPhone(s);
                delete[] s;
                break;
            }
            catch (InvalidDataException& e) {
                delete[] s;
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }
    else if (field == 4) {
        for (;;) {
            int d = readInt("Новый день рождения: ", 1, 31);
            int m = readInt("Новый месяц рождения: ", 1, 12);
            int y = readInt("Новый год рождения: ", 1, 9999);
            try {
                note.setBirthday(d, m, y);
                break;
            }
            catch (InvalidDataException& e) {
                cout << "Ошибка: " << e.what() << ". Введите дату заново." << endl;
            }
        }
    }
    else {
        cout << "Введите новые данные записи:\n";
        NOTE tmp;
        cin >> tmp;
        note = tmp;
    }
    cout << "Запись изменена. Если менялись фамилия или имя, выполните пункт 7 (сортировка по алфавиту).\n";
}

static void removeNote(NoteList& list) {
    if (list.size() == 0) throw EmptyListException("Список пуст — удалять нечего");
    cout << list;
    int n = readInt("Номер удаляемой записи: ", 1, list.size()) - 1;
    list.removeAt(n);
    cout << "Запись удалена.\n";
}

static void showByMonth(const NoteList& list) {
    int month = readInt("Введите номер месяца (1-12): ", 1, 12);
    cout << "Родились в месяце №" << month << ":\n";
    int found = list.printByMonth(cout, month);
    if (found == 0) cout << "Людей, родившихся в этом месяце, нет.\n";
}

static void part1() {
    NoteList list;
    for (;;) {
        printPart1Menu();
        int choice = readInt("Ваш выбор: ", 0, 8);
        if (choice == 0) break;
        try {
            switch (choice) {
            case 1: cout << list; break;
            case 2: addNote(list, 0); break;
            case 3: addNote(list, 1); break;
            case 4: addNote(list, 2); break;
            case 5: editNote(list); break;
            case 6: removeNote(list); break;
            case 7: list.sort(); cout << "Список отсортирован по алфавиту.\n"; break;
            case 8: showByMonth(list); break;
            }
        }
        catch (InputEndException&) {
            throw;
        }
        catch (AppException& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
}

static char* readMultiline() {
    cout << "Вводите текст. Для завершения введите отдельную строку END\n";
    ostringstream out;
    bool first = true;
    for (;;) {
        char* line = readLine(cin);
        if (line[0] == 'E' && line[1] == 'N' && line[2] == 'D' && line[3] == '\0') {
            delete[] line;
            break;
        }
        if (!first) out << '\n';
        first = false;
        out << line;
        delete[] line;
    }
    string s = out.str();
    if (!s.empty()) s += '\n';
    return copyString(s.c_str());
}

static void printPart2Menu() {
    cout << "\n===== Часть 2. Текст из файла (файловые и строковые потоки) =====\n"
        << "1. Показать все объекты\n"
        << "2. Добавить объект (файл) в конец\n"
        << "3. Добавить объект (файл) на выбранную позицию\n"
        << "4. Редактировать объект\n"
        << "5. Удалить объект\n"
        << "6. Показать исходный текст объекта\n"
        << "7. Показать обработанный текст (гласные в начале слов → заглавные)\n"
        << "8. Сохранить обработанный текст в файл\n"
        << "9. Создать текстовый файл вводом с клавиатуры\n"
        << "0. Назад в главное меню\n";
}

static void addText(TextList& list, bool atPosition) {
    int pos = list.size();
    if (atPosition) {
        cout << "Сейчас объектов: " << list.size() << ".\n";
        pos = readInt("Номер позиции для нового объекта: ", 1, list.size() + 1) - 1;
    }
    char* fname = readText("Имя файла для чтения: ");
    try {
        VowelText tmp(fname);
        delete[] fname;
        fname = nullptr;
        tmp.load();
        list.insertAt(pos, tmp);
        cout << "Объект добавлен, файл прочитан.\n";
    }
    catch (...) {
        delete[] fname;
        throw;
    }
}

static void editText(TextList& list) {
    if (list.size() == 0) throw EmptyListException("Список объектов пуст — редактировать нечего");
    cout << list;
    int n = readInt("Номер редактируемого объекта: ", 1, list.size()) - 1;
    VowelText& obj = list[n];

    cout << "Что изменить?\n"
        << "1. Имя файла (и прочитать новый файл)\n"
        << "2. Перечитать текущий файл\n"
        << "3. Заменить текст вводом с клавиатуры\n"
        << "0. Отмена\n";
    int c = readInt("Ваш выбор: ", 0, 3);
    if (c == 0) return;

    if (c == 1) {
        char* fname = readText("Новое имя файла: ");
        try {
            VowelText tmp(fname);
            delete[] fname;
            fname = nullptr;
            tmp.load();
            obj = tmp;
        }
        catch (...) {
            delete[] fname;
            throw;
        }
        cout << "Имя файла изменено, текст загружен.\n";
    }
    else if (c == 2) {
        obj.load();
        cout << "Файл перечитан.\n";
    }
    else {
        char* text = readMultiline();
        try {
            obj.setContent(text);
        }
        catch (...) {
            delete[] text;
            throw;
        }
        delete[] text;
        cout << "Текст объекта заменён.\n";
    }
}

static void removeText(TextList& list) {
    if (list.size() == 0) throw EmptyListException("Список объектов пуст — удалять нечего");
    cout << list;
    int n = readInt("Номер удаляемого объекта: ", 1, list.size()) - 1;
    list.removeAt(n);
    cout << "Объект удалён.\n";
}

static VowelText& chooseText(TextList& list) {
    if (list.size() == 0) throw EmptyListException("Список объектов пуст — сначала добавьте объект");
    cout << list;
    int n = readInt("Номер объекта: ", 1, list.size()) - 1;
    return list[n];
}

static void showOriginal(TextList& list) {
    VowelText& obj = chooseText(list);
    cout << "Исходный текст\n" << obj.getContent();
}

static void showProcessed(TextList& list) {
    VowelText& obj = chooseText(list);
    char* res = obj.process();
    cout << "Обработанный текст\n" << res;
    cout << "Изменено слов: " << obj.getChangedWords() << endl;
    delete[] res;
}

static void saveProcessed(TextList& list) {
    VowelText& obj = chooseText(list);
    char* res = obj.process();
    char* fname = nullptr;
    try {
        fname = readText("Имя файла для сохранения результата: ");
        TextFile::writeFile(fname, res);
        cout << "Результат сохранён в файл «" << fname << "».\n";
    }
    catch (...) {
        delete[] fname;
        delete[] res;
        throw;
    }
    delete[] fname;
    delete[] res;
}

static void createFile() {
    char* fname = readText("Имя создаваемого файла: ");
    char* text = nullptr;
    try {
        text = readMultiline();
        TextFile::writeFile(fname, text);
        cout << "Файл «" << fname << "» создан.\n";
    }
    catch (...) {
        delete[] fname;
        delete[] text;
        throw;
    }
    delete[] fname;
    delete[] text;
}

static void part2() {
    TextList list;
    for (;;) {
        printPart2Menu();
        int choice = readInt("Ваш выбор: ", 0, 9);
        if (choice == 0) break;
        try {
            switch (choice) {
            case 1: cout << list; break;
            case 2: addText(list, false); break;
            case 3: addText(list, true); break;
            case 4: editText(list); break;
            case 5: removeText(list); break;
            case 6: showOriginal(list); break;
            case 7: showProcessed(list); break;
            case 8: saveProcessed(list); break;
            case 9: createFile(); break;
            }
        }
        catch (InputEndException&) {
            throw;
        }
        catch (AppException& e) {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        for (;;) {
            cout << "\nГЛАВНОЕ МЕНЮ\n"
                << "1. Часть 1: записи NOTE (стандартные потоки)\n"
                << "2. Часть 2: текст из файла (файловые и строковые потоки)\n"
                << "0. Выход\n";
            int choice = readInt("Ваш выбор: ", 0, 2);
            if (choice == 0) break;
            if (choice == 1) part1();
            else part2();
        }
    }
    catch (InputEndException& e) {
        cout << "\n" << e.what() << ". Программа завершена." << endl;
    }
    catch (AppException& e) {
        cout << "Необработанная ошибка: " << e.what() << endl;
        return 1;
    }
    catch (bad_alloc&) {
        cout << "Не хватает памяти. Программа завершена." << endl;
        return 1;
    }
    return 0;
}
