#pragma once
#include "Student.h"


class Teacher {
public:
	std::vector<Mail> MailBox;
	std::vector<Student> Group;

	Teacher();

	Teacher(std::vector<std::string>& StudLines);

	void addStudent(Student& s);

	void giveTasks(QuadrEq& task);

	int findSt(std::string& n, std::string& sn);

	void checkMailBox();

	void printTable();

	~Teacher();
};
