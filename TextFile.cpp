#include "TextFile.h"
#include "Utils.h"
#include "Exceptions.h"
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

int TextFile::counter = 0;

void TextFile::validateFileName(const char* s) {
    if (!s) s = "";
    bool hasChar = false;
    for (const char* p = s; *p; ++p)
        if (*p != ' ' && *p != '\t') hasChar = true;
    if (!hasChar) throw InvalidDataException("Имя файла не должно быть пустым");
}

TextFile::TextFile() : id(++counter), fileName(copyString("input.txt")), content(copyString("")), length(0) {
    cout << "[TextFile #" << id << "] Вызван конструктор без параметров" << endl;
}

TextFile::TextFile(const char* file) : id(0), fileName(nullptr), content(nullptr), length(0) {
    validateFileName(file);
    id = ++counter;
    fileName = copyString(file);
    content = copyString("");
    cout << "[TextFile #" << id << "] Вызван конструктор с параметрами (файл " << fileName << ")" << endl;
}

TextFile::TextFile(const TextFile& other)
    : id(++counter), fileName(copyString(other.fileName)), content(copyString(other.content)), length(other.length) {
    cout << "[TextFile #" << id << "] Вызван конструктор копирования (копия объекта #" << other.id << ")" << endl;
}

TextFile::~TextFile() {
    cout << "[TextFile #" << id << "] Вызван деструктор (файл " << fileName << ")" << endl;
    delete[] fileName;
    delete[] content;
}

TextFile& TextFile::operator=(const TextFile& other) {
    if (this == &other) return *this;
    char* f = copyString(other.fileName);
    char* c = copyString(other.content);
    delete[] fileName;
    delete[] content;
    fileName = f;
    content = c;
    length = other.length;
    return *this;
}

int TextFile::getId() const { return id; }
const char* TextFile::getFileName() const { return fileName; }
const char* TextFile::getContent() const { return content; }
int TextFile::getLength() const { return length; }

void TextFile::setFileName(const char* file) {
    validateFileName(file);
    char* c = copyString(file);
    delete[] fileName;
    fileName = c;
}

void TextFile::setContent(const char* text) {
    char* c = copyString(text);
    delete[] content;
    content = c;
    length = (int)strlen(content);
}

void TextFile::load() {
    ifstream f(fileName);
    if (!f.is_open()) throw FileException("Не удалось открыть файл для чтения (проверьте имя и путь)");
    ostringstream buf;
    buf << f.rdbuf();
    if (f.bad()) throw FileException("Ошибка при чтении файла");
    string s = buf.str();   // std::string — только как результат строкового потока
    char* c = new char[s.size() + 1];
    memcpy(c, s.c_str(), s.size() + 1);
    delete[] content;
    content = c;
    length = (int)s.size();
}

void TextFile::writeFile(const char* file, const char* text) {
    validateFileName(file);
    ofstream f(file);
    if (!f.is_open()) throw FileException("Не удалось открыть файл для записи");
    f << text;
    if (!f) throw FileException("Ошибка при записи в файл");
}

char* TextFile::process() const { return copyString(content); }

ostream& operator<<(ostream& os, const TextFile& t) {
    os << "файл «" << t.fileName << "», символов (байт) в памяти: " << t.length;
    return os;
}
