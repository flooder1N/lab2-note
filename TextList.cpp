#include "TextList.h"
#include "Exceptions.h"

using namespace std;

int TextList::counter = 0;

TextList::TextList() : id(++counter), items(new VowelText*[4]), count(0), capacity(4) {
    cout << "[TextList #" << id << "] Вызван конструктор без параметров" << endl;
}

TextList::TextList(int initialCapacity) : id(0), items(nullptr), count(0), capacity(0) {
    if (initialCapacity < 1) throw InvalidDataException("Начальная ёмкость списка должна быть положительной");
    id = ++counter;
    capacity = initialCapacity;
    items = new VowelText*[capacity];
    cout << "[TextList #" << id << "] Вызван конструктор с параметрами (ёмкость " << capacity << ")" << endl;
}

TextList::TextList(const TextList& other)
    : id(++counter), items(new VowelText*[other.capacity]), count(0), capacity(other.capacity) {
    for (int i = 0; i < other.count; i++) items[count++] = new VowelText(*other.items[i]);
    cout << "[TextList #" << id << "] Вызван конструктор копирования (копия списка #" << other.id << ")" << endl;
}

TextList::~TextList() {
    cout << "[TextList #" << id << "] Вызван деструктор (объектов: " << count << ")" << endl;
    for (int i = 0; i < count; i++) delete items[i];
    delete[] items;
}

TextList& TextList::operator=(const TextList& other) {
    if (this == &other) return *this;
    VowelText** fresh = new VowelText*[other.capacity];
    int n = 0;
    try {
        for (; n < other.count; n++) fresh[n] = new VowelText(*other.items[n]);
    } catch (...) {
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

VowelText& TextList::operator[](int index) {
    if (index < 0 || index >= count) throw IndexException("Нет объекта с таким номером");
    return *items[index];
}

const VowelText& TextList::operator[](int index) const {
    if (index < 0 || index >= count) throw IndexException("Нет объекта с таким номером");
    return *items[index];
}

int TextList::size() const { return count; }

void TextList::grow() {
    int newCap = capacity * 2;
    VowelText** bigger = new VowelText*[newCap];
    for (int i = 0; i < count; i++) bigger[i] = items[i];
    delete[] items;
    items = bigger;
    capacity = newCap;
}

void TextList::add(const VowelText& t) { insertAt(count, t); }

void TextList::insertAt(int index, const VowelText& t) {
    if (index < 0 || index > count) throw IndexException("Недопустимая позиция для вставки");
    VowelText* copy = new VowelText(t);
    if (count == capacity) {
        try { grow(); } catch (...) { delete copy; throw; }
    }
    for (int i = count; i > index; i--) items[i] = items[i - 1];
    items[index] = copy;
    count++;
}

void TextList::removeAt(int index) {
    if (count == 0) throw EmptyListException("Список объектов пуст — удалять нечего");
    if (index < 0 || index >= count) throw IndexException("Нет объекта с таким номером");
    delete items[index];
    for (int i = index; i < count - 1; i++) items[i] = items[i + 1];
    count--;
}

ostream& operator<<(ostream& os, const TextList& list) {
    if (list.count == 0) {
        os << "(список объектов пуст)" << endl;
        return os;
    }
    for (int i = 0; i < list.count; i++) os << (i + 1) << ". " << *list.items[i] << endl;
    return os;
}
