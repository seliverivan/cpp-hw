#pragma once
#include "Mail.h"
#include "MyRand.h"

class Student {
public:
	int quality;
	int points;
	std::string surname;
	std::string name;

	Student();

	Student(int q, std::string& studName);

	std::vector<double> SolveTask(QuadrEq& Task);

	Mail SendMail(const QuadrEq& task, const std::vector<double>& roots);

	~Student();
};