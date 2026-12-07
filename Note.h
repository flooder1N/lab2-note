#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <iostream>


class Note {
private:
	static int counter;
	int id;
	char* name[2];
	char* phone;
	int* birthday;

	static void validateName(const char* s, const char* label);
	static void validatePhone(const char* s);
	static void validateBirthday(int day, int month, int year);

public:
	Note();
	Note(const char* surname, const char* firstname, const char* phoneNumber, int day, int month, int year);
	Note(const Note& other);
	~Note();

	Note& operator=(const Note& other);
	bool operator==(const Note& other) const;
	bool operator!=(const Note& other) const;
	bool operator<(const Note& other) const;

	int getId() const;
	const char* getSurname() const;
	const char* getName() const;
	const char* getPhone() const;
	int getDay() const;
	int getMonth() const;
	int getYear() const;
	int getBirthday() const;

	void setSurname(const char* s);
	void setName(const char* s);
	void setPhone(const char* s);
	void setBirthday(int day, int month, int year);

	friend std::ostream& operator<<(std::ostream& os, const Note& n);
	friend std::istream& operator>>(std::istream& os, Note& n);
};

#endif 