#include "VowelText.h"
#include "Utils.h"
#include "Exceptions.h"
#include <cstring>
#include <sstream>
#include <string>

using namespace std;

static bool isAsciiLetter(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

VowelText::VowelText() : TextFile(), changedWords(0) {
    cout << "[VowelText #" << id << "] Вызван конструктор без параметров" << endl;
}

VowelText::VowelText(const char* file) : TextFile(file), changedWords(0) {
    cout << "[VowelText #" << id << "] Вызван конструктор с параметрами (файл " << fileName << ")" << endl;
}

VowelText::VowelText(const char* file, const char* text) : TextFile(file), changedWords(0) {
    setContent(text);
    cout << "[VowelText #" << id << "] Вызван конструктор с параметрами (файл " << fileName
         << ", задан текст)" << endl;
}

VowelText::VowelText(const VowelText& other) : TextFile(other), changedWords(other.changedWords) {
    cout << "[VowelText #" << id << "] Вызван конструктор копирования (копия объекта #" << other.id << ")" << endl;
}

VowelText::~VowelText() {
    cout << "[VowelText #" << id << "] Вызван деструктор" << endl;
}

VowelText& VowelText::operator=(const VowelText& other) {
    if (this == &other) return *this;
    TextFile::operator=(other);
    changedWords = other.changedWords;
    return *this;
}

int VowelText::getChangedWords() const { return changedWords; }

void VowelText::setChangedWords(int n) {
    if (n < 0) throw InvalidDataException("Количество слов не может быть отрицательным");
    changedWords = n;
}

bool VowelText::isVowel(char c) {
    switch (c) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            return true;
        default:
            return false;
    }
}

char* VowelText::process() const {
    changedWords = 0;
    istringstream in(content);
    ostringstream out;
    int bufSize = length + 2;
    char* line = new char[bufSize];
    bool firstLine = true;

    while (in.getline(line, bufSize)) {
        if (!firstLine) out << '\n';
        firstLine = false;
        int len = (int)strlen(line);
        bool inWord = false;
        for (int i = 0; i < len; i++) {
            unsigned char c = (unsigned char)line[i];
            if (isAsciiLetter(c)) {
                if (!inWord) {
                    inWord = true;
                    if (isVowel((char)c) && c >= 'a' && c <= 'z') {
                        c = (unsigned char)(c - 'a' + 'A');
                        changedWords++;
                    }
                }
            } else if (c == '\'' && inWord && i + 1 < len && isAsciiLetter((unsigned char)line[i + 1])) {
                // апостроф внутри слова (don't) — слово продолжается
            } else {
                inWord = false;
            }
            out << (char)c;
        }
    }
    delete[] line;
    if (length > 0 && content[length - 1] == '\n') out << '\n';

    string s = out.str();
    char* result = new char[s.size() + 1];
    memcpy(result, s.c_str(), s.size() + 1);
    return result;
}

ostream& operator<<(ostream& os, const VowelText& t) {
    os << static_cast<const TextFile&>(t) << ", слов изменено при последней обработке: " << t.changedWords;
    return os;
}
