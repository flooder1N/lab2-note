#include "Note.h"
#include "Utils.h"
#include "Exceptions.h"
#include <cstring>
#include <cstdio>
#include <iomanip>

using namespace std;

int Note::counter = 0;

void Note::validateName(const char* s, const char* label) {
    if (!s) s = "";
    char msg[160];
    bool hasChar = false;
    for (const char* p = s; *p; ++p) {
        unsigned char c = (unsigned char)*p;
        if (c != ' ' && c != '\t') hasChar = true;
        if (c >= '0' && c <= '9') {
            snprintf(msg, sizeof msg, "Поле «%s» не должно содержать цифр", label);
            throw InvalidDataException(msg);
        }
    }
    if (!hasChar) {
        snprintf(msg, sizeof msg, "Поле «%s» не должно быть пустым", label);
        throw InvalidDataException(msg);
    }
    if (strlen(s) > 50) {
        snprintf(msg, sizeof msg, "Поле «%s» слишком длинное (максимум 50 байт)", label);
        throw InvalidDataException(msg);
    }
}

void Note::validatePhone(const char* s) {
    if (!s) s = "";
    int digits = 0;
    for (const char* p = s; *p; ++p) {
        char c = *p;
        if (c >= '0' && c <= '9') digits++;
        else if (c != '+' && c != '-' && c != ' ' && c != '(' && c != ')')
            throw InvalidDataException("Телефон может содержать только цифры, пробелы и символы + - ( )");
    }
    if (digits < 5 || digits > 15)
        throw InvalidDataException("В номере телефона должно быть от 5 до 15 цифр");
}

void Note::validateDate(int day, int month, int year) {
    if (year < 1 || year > 9999) throw InvalidDataException("Год должен быть от 1 до 9999");
    if (month < 1 || month > 12) throw InvalidDataException("Месяц должен быть от 1 до 12");
    if (day < 1 || day > daysInMonth(month, year)) {
        char msg[160];
        snprintf(msg, sizeof msg, "В этом месяце дней: от 1 до %d", daysInMonth(month, year));
        throw InvalidDataException(msg);
    }
}

// конструкторы / деструктор
Note::Note() : id(++counter) {
    name[0] = copyString("Неизвестно");
    name[1] = copyString("Неизвестно");
    phone = copyString("00000");
    birthday = new int[3] {1, 1, 2000};
    cout << "[NOTE #" << id << "] Вызван конструктор без параметров" << endl;
}

Note::Note(const char* surname, const char* firstName, const char* phoneNumber,
    int day, int month, int year) : id(0) {
    validateName(surname, "Фамилия");
    validateName(firstName, "Имя");
    validatePhone(phoneNumber);
    validateDate(day, month, year);
    id = ++counter;
    name[0] = copyString(surname);
    name[1] = copyString(firstName);
    phone = copyString(phoneNumber);
    birthday = new int[3] {day, month, year};
    cout << "[NOTE #" << id << "] Вызван конструктор с параметрами (" << name[0] << " " << name[1] << ")" << endl;
}

Note::Note(const Note& other) : id(++counter) {
    name[0] = copyString(other.name[0]);
    name[1] = copyString(other.name[1]);
    phone = copyString(other.phone);
    birthday = new int[3] {other.birthday[0], other.birthday[1], other.birthday[2]};
    cout << "[NOTE #" << id << "] Вызван конструктор копирования (копия объекта #" << other.id << ")" << endl;
}

Note::~Note() {
    cout << "[NOTE #" << id << "] Вызван деструктор (" << name[0] << " " << name[1] << ")" << endl;
    delete[] name[0];
    delete[] name[1];
    delete[] phone;
    delete[] birthday;
}

// операторы
Note& Note::operator=(const Note& other) {
    if (this == &other) return *this;
    char* s = copyString(other.name[0]);
    char* n = copyString(other.name[1]);
    char* p = copyString(other.phone);
    delete[] name[0];
    delete[] name[1];
    delete[] phone;
    name[0] = s;
    name[1] = n;
    phone = p;
    for (int i = 0; i < 3; i++) birthday[i] = other.birthday[i];
    return *this;
}

bool Note::operator==(const Note& o) const {
    return strcmp(name[0], o.name[0]) == 0 && strcmp(name[1], o.name[1]) == 0 &&
        strcmp(phone, o.phone) == 0 &&
        birthday[0] == o.birthday[0] && birthday[1] == o.birthday[1] && birthday[2] == o.birthday[2];
}

bool Note::operator!=(const Note& o) const { return !(*this == o); }

bool Note::operator<(const Note& o) const {
    int c = compareIgnoreCase(name[0], o.name[0]);
    if (c != 0) return c < 0;
    return compareIgnoreCase(name[1], o.name[1]) < 0;
}

// get
int Note::getId() const { return id; }
const char* Note::getSurname() const { return name[0]; }
const char* Note::getName() const { return name[1]; }
const char* Note::getPhone() const { return phone; }
int Note::getDay() const { return birthday[0]; }
int Note::getMonth() const { return birthday[1]; }
int Note::getYear() const { return birthday[2]; }

int Note::getBirthday(int index) const {
    if (index < 0 || index > 2) throw IndexException("Индекс даты рождения должен быть 0 (день), 1 (месяц) или 2 (год)");
    return birthday[index];
}

// set
void Note::setSurname(const char* s) {
    validateName(s, "Фамилия");
    char* c = copyString(s);
    delete[] name[0];
    name[0] = c;
}

void Note::setName(const char* s) {
    validateName(s, "Имя");
    char* c = copyString(s);
    delete[] name[1];
    name[1] = c;
}

void Note::setPhone(const char* s) {
    validatePhone(s);
    char* c = copyString(s);
    delete[] phone;
    phone = c;
}

void Note::setBirthday(int day, int month, int year) {
    validateDate(day, month, year);
    birthday[0] = day;
    birthday[1] = month;
    birthday[2] = year;
}

// потоки 
ostream& operator<<(ostream& os, const Note& n) {
    os << n.name[0] << " " << n.name[1] << ", тел.: " << n.phone << ", дата рождения: ";
    char old = os.fill('0');
    os << setw(2) << n.birthday[0] << '.' << setw(2) << n.birthday[1] << '.' << setw(4) << n.birthday[2];
    os.fill(old);
    return os;
}

istream& operator>>(istream& is, Note& n) {
    bool inter = (&is == &cin);   // с клавиатуры — с приглашениями и повторами при ошибках
    Note tmp;
    static const char* prompts[3] = { "Фамилия: ", "Имя: ", "Номер телефона: " };

    for (int field = 0; field < 3; field++) {
        for (;;) {
            if (inter) cout << prompts[field];
            char* s = readLine(is);
            try {
                if (field == 0) tmp.setSurname(s);
                else if (field == 1) tmp.setName(s);
                else tmp.setPhone(s);
                delete[] s;
                break;
            }
            catch (InvalidDataException& e) {
                delete[] s;
                if (!inter) throw;
                cout << "Ошибка: " << e.what() << endl;
            }
        }
    }

    static const char* dprompts[3] = { "День рождения (число): ", "Месяц рождения (1-12): ", "Год рождения: " };
    for (;;) {
        try {
            int v[3] = { 0, 0, 0 };
            for (int i = 0; i < 3; i++) {
                if (inter) cout << dprompts[i];
                char* t = readLine(is);
                try {
                    v[i] = parseInt(t);
                }
                catch (...) {
                    delete[] t;
                    throw;
                }
                delete[] t;
            }
            tmp.setBirthday(v[0], v[1], v[2]);
            break;
        }
        catch (InvalidDataException& e) {
            if (!inter) throw;
            cout << "Ошибка: " << e.what() << ". Введите дату заново." << endl;
        }
    }

    n = tmp;
    return is;
}
