#ifndef TEXTFILE_H
#define TEXTFILE_H

#include <iostream>

// Базовый класс: текстовый файл и его содержимое, загруженное в динамическую память.
class TextFile {
protected:
    static int counter;
    int id;
    char* fileName;
    char* content;
    int length;

    static void validateFileName(const char* s);

public:
    TextFile();
    explicit TextFile(const char* file);
    TextFile(const TextFile& other);
    virtual ~TextFile();

    TextFile& operator=(const TextFile& other);

    // get
    int getId() const;
    const char* getFileName() const;
    const char* getContent() const;
    int getLength() const;

    // set
    void setFileName(const char* file);
    void setContent(const char* text);

    // Чтение содержимого файла (через строковый поток). Бросает FileException.
    void load();

    // Запись текста в файл. Бросает FileException.
    static void writeFile(const char* file, const char* text);

    // Обработка текста; в базовом классе — просто копия (delete[] — на вызывающем).
    virtual char* process() const;

    friend std::ostream& operator<<(std::ostream& os, const TextFile& t);
};

#endif
