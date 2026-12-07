#include "Utils.h"
#include "Exceptions.h"
#include <cstring>
#include <cstdlib>
#include <cctype>

using namespace std;

char* copyString(const char* s) {
    if (!s) s = "";
    size_t n = strlen(s);
    char* r = new char[n + 1];
    memcpy(r, s, n + 1);
    return r;
}

char* readLine(istream& is) {
    int cap = 32, len = 0;
    char* buf = new char[cap];
    int c;
    bool any = false;
    while ((c = is.get()) != EOF && c != '\n') {
        any = true;
        if (len + 1 >= cap) {
            char* nb = new char[cap * 2];
            memcpy(nb, buf, len);
            delete[] buf;
            buf = nb;
            cap *= 2;
        }
        buf[len++] = (char)c;
    }
    if (c == EOF && !any) {
        delete[] buf;
        throw InputEndException("Достигнут конец ввода");
    }
    if (len > 0 && buf[len - 1] == '\r') len--;
    buf[len] = '\0';
    return buf;
}

int parseInt(const char* s) {
    if (!s) throw InvalidDataException("Пустой ввод: ожидалось целое число");
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '\0') throw InvalidDataException("Пустой ввод: ожидалось целое число");
    char* end = nullptr;
    long v = strtol(s, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') throw InvalidDataException("Введено не целое число");
    if (v > 1000000000L || v < -1000000000L) throw InvalidDataException("Число слишком большое");
    return (int)v;
}

char* readText(const char* prompt) {
    cout << prompt;
    return readLine(cin);
}

int readInt(const char* prompt, int lo, int hi) {
    for (;;) {
        cout << prompt;
        char* line = readLine(cin);
        try {
            int v = parseInt(line);
            delete[] line;
            line = nullptr;
            if (v < lo || v > hi) throw InvalidDataException("Число вне допустимого диапазона");
            return v;
        }
        catch (InvalidDataException& e) {
            delete[] line;
            cout << "Ошибка: " << e.what() << " (допустимо от " << lo << " до " << hi << ")" << endl;
        }
    }
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int month, int year) {
    static const int d[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month < 1 || month > 12) return 0;
    if (month == 2 && isLeapYear(year)) return 29;
    return d[month - 1];
}

// ---- сравнение строк с учётом UTF-8 ----
static unsigned nextCodePoint(const char*& p) {
    unsigned char c = (unsigned char)p[0];
    if (c < 0x80) { p++; return c; }
    if ((c & 0xE0) == 0xC0 && p[1]) {
        unsigned cp = ((c & 0x1Fu) << 6) | ((unsigned char)p[1] & 0x3Fu);
        p += 2;
        return cp;
    }
    if ((c & 0xF0) == 0xE0 && p[1] && p[2]) {
        unsigned cp = ((c & 0x0Fu) << 12) | (((unsigned char)p[1] & 0x3Fu) << 6) | ((unsigned char)p[2] & 0x3Fu);
        p += 3;
        return cp;
    }
    p++;
    return c;
}

static unsigned foldKey(unsigned cp) {
    if (cp < 0x80) return (unsigned)tolower((int)cp) * 2;
    if (cp >= 0x410 && cp <= 0x42F) cp += 0x20;     
    else if (cp == 0x401) cp = 0x451;               
    else if (cp >= 0x400 && cp <= 0x40F) cp += 0x50;
    if (cp == 0x451) return 0x435u * 2 + 1;          
    return cp * 2;
}

int compareIgnoreCase(const char* a, const char* b) {
    if (!a) a = "";
    if (!b) b = "";
    while (*a && *b) {
        unsigned ka = foldKey(nextCodePoint(a));
        unsigned kb = foldKey(nextCodePoint(b));
        if (ka != kb) return ka < kb ? -1 : 1;
    }
    if (*a) return 1;
    if (*b) return -1;
    return 0;
}
