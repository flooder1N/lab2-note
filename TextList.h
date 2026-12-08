#ifndef TEXTLIST_H
#define TEXTLIST_H

#include <iostream>
#include "VowelText.h"

// Динамический массив указателей на VowelText (без STL-контейнеров).
class TextList {
private:
    static int counter;
    int id;
    VowelText** items;
    int count;
    int capacity;

    void grow();

public:
    TextList();
    explicit TextList(int initialCapacity);
    TextList(const TextList& other);
    ~TextList();

    TextList& operator=(const TextList& other);
    VowelText& operator[](int index);
    const VowelText& operator[](int index) const;

    int size() const;
    void add(const VowelText& t);
    void insertAt(int index, const VowelText& t);
    void removeAt(int index);

    friend std::ostream& operator<<(std::ostream& os, const TextList& list);
};

#endif
