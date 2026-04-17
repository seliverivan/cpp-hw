#pragma once
#include "Student.h"


class Teacher {
private:
	std::vector<Mail> MailBox;
	std::vector<Student> Group;

public:

	Teacher() = default;

	Teacher(std::vector<std::string>& StudLines);

	void addStudent(Student& s);

	void giveTasks(QuadrEq& task);

	int findSt(std::string& n, std::string& sn);

	void checkMailBox();

	void printTable();

	~Teacher() = default;
};
