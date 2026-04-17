#pragma once
#include "Mail.h"
#include "MyRand.h"

class Student {
private:
	int quality;
	int points;
	std::string surname;
	std::string name;

public:

	Student() = default;

	Student(int q, std::string& studName);

	std::string getName();

	std::string getSurName();

	int getPoints();

	void addPoint();

	std::vector<double> SolveTask(QuadrEq& Task);

	Mail SendMail(const QuadrEq& task, const std::vector<double>& roots);

	~Student() = default;
};
