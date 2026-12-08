#include "NoteList.h"
#include "Exceptions.h"

using namespace std;

int NoteList::counter = 0;

NoteList::NoteList() : id(++counter), items(new NOTE* [4]), count(0), capacity(4) {
    cout << "[NoteList #" << id << "] Вызван конструктор без параметров" << endl;
}

NoteList::NoteList(int initialCapacity) : id(0), items(nullptr), count(0), capacity(0) {
    if (initialCapacity < 1) throw InvalidDataException("Начальная ёмкость списка должна быть положительной");
    id = ++counter;
    capacity = initialCapacity;
    items = new NOTE * [capacity];
    cout << "[NoteList #" << id << "] Вызван конструктор с параметрами (ёмкость " << capacity << ")" << endl;
}

NoteList::NoteList(const NoteList& other)
    : id(++counter), items(new NOTE* [other.capacity]), count(0), capacity(other.capacity) {
    for (int i = 0; i < other.count; i++) items[count++] = new NOTE(*other.items[i]);
    cout << "[NoteList #" << id << "] Вызван конструктор копирования (копия списка #" << other.id << ")" << endl;
}

NoteList::~NoteList() {
    cout << "[NoteList #" << id << "] Вызван деструктор (записей: " << count << ")" << endl;
    for (int i = 0; i < count; i++) delete items[i];
    delete[] items;
}

NoteList& NoteList::operator=(const NoteList& other) {
    if (this == &other) return *this;
    NOTE** fresh = new NOTE * [other.capacity];
    int n = 0;
    try {
        for (; n < other.count; n++) fresh[n] = new NOTE(*other.items[n]);
    }
    catch (...) {
        for (int i = 0; i < n; i++) delete fresh[i];
        delete[] fresh;
        throw;
    }
    for (int i = 0; i < count; i++) delete items[i];
    delete[] items;
    items = fresh;
    count = n;
    capacity = other.capacity;
    return *this;
}

NOTE& NoteList::operator[](int index) {
    if (index < 0 || index >= count) throw IndexException("Нет записи с таким номером");
    return *items[index];
}

const NOTE& NoteList::operator[](int index) const {
    if (index < 0 || index >= count) throw IndexException("Нет записи с таким номером");
    return *items[index];
}

int NoteList::size() const { return count; }

void NoteList::grow() {
    int newCap = capacity * 2;
    NOTE** bigger = new NOTE * [newCap];
    for (int i = 0; i < count; i++) bigger[i] = items[i];
    delete[] items;
    items = bigger;
    capacity = newCap;
}

void NoteList::add(const NOTE& note) { insertAt(count, note); }

void NoteList::insertAt(int index, const NOTE& note) {
    if (index < 0 || index > count) throw IndexException("Недопустимая позиция для вставки");
    NOTE* copy = new NOTE(note);
    if (count == capacity) {
        try { grow(); }
        catch (...) { delete copy; throw; }
    }
    for (int i = count; i > index; i--) items[i] = items[i - 1];
    items[index] = copy;
    count++;
}

void NoteList::insertSorted(const NOTE& note) {
    int pos = 0;
    while (pos < count && !(note < *items[pos])) pos++;
    insertAt(pos, note);
}

void NoteList::removeAt(int index) {
    if (count == 0) throw EmptyListException("Список пуст — удалять нечего");
    if (index < 0 || index >= count) throw IndexException("Нет записи с таким номером");
    delete items[index];
    for (int i = index; i < count - 1; i++) items[i] = items[i + 1];
    count--;
}

void NoteList::sort() {
    for (int i = 1; i < count; i++) {
        NOTE* key = items[i];
        int j = i - 1;
        while (j >= 0 && *key < *items[j]) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

int NoteList::printByMonth(ostream& os, int month) const {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (items[i]->getMonth() == month) {
            os << "  " << *items[i] << endl;
            found++;
        }
    }
    return found;
}

ostream& operator<<(ostream& os, const NoteList& list) {
    if (list.count == 0) {
        os << "(список пуст)" << endl;
        return os;
    }
    for (int i = 0; i < list.count; i++) os << (i + 1) << ". " << *list.items[i] << endl;
    return os;
}
