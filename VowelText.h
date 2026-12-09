#ifndef VOWELTEXT_H
#define VOWELTEXT_H

#include "TextFile.h"

// Наследник TextFile: английский текст, в котором каждое слово,
// начинающееся с гласной буквы, получает заглавную первую букву.
class VowelText : public TextFile {
private:
    mutable int changedWords;   // сколько слов изменено при последней обработке

public:
    VowelText();
    explicit VowelText(const char* file);
    VowelText(const char* file, const char* text);
    VowelText(const VowelText& other);
    ~VowelText() override;

    VowelText& operator=(const VowelText& other);

    int getChangedWords() const;
    void setChangedWords(int n);

    static bool isVowel(char c);   // a e i o u (любой регистр)

    // Замена первых букв слов на гласные — через строковые потоки.
    char* process() const override;

    friend std::ostream& operator<<(std::ostream& os, const VowelText& t);
};

#endif
