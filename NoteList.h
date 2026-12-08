#ifndef NOTELIST_H
#define NOTELIST_H

#include <iostream>
#include "Note.h"

class NoteList {
private:
    static int counter;
    int id;
    NOTE** items;
    int count;
    int capacity;

    void grow();

public:
    NoteList();
    explicit NoteList(int initialCapacity);
    NoteList(const NoteList& other);
    ~NoteList();

    NoteList& operator=(const NoteList& other);
    NOTE& operator[](int index);
    const NOTE& operator[](int index) const;

    int size() const;

    void add(const NOTE& note);                 
    void insertAt(int index, const NOTE& note); 
    void insertSorted(const NOTE& note);     
    void removeAt(int index);
    void sort();                           

    int printByMonth(std::ostream& os, int month) const;

    friend std::ostream& operator<<(std::ostream& os, const NoteList& list);
};

#endif
