#include "Student.h"
#include <clocale> 

Student::Student(int q, std::string& studName) {

	int firstSpace = studName.find(" ", 0);

	name = studName.substr(0, firstSpace);
	surname = studName.substr(firstSpace + 1);
	quality = q;
	points = 0;
}

std::string Student::getName() {
	return name;
}

std::string Student::getSurName() {
	return surname;
}

int Student::getPoints() {
	return points;
}

void Student::addPoint() {
	++points;
}

std::vector<double> Student::SolveTask(QuadrEq& Task) {

	std::vector<double> roots;
	std::uniform_int_distribution<> distrib(0, 1);

	if (quality == 0) {
		roots.push_back(0);
	}
	else {
		roots = Task.solveEq();
	}
	if (quality == 1) {
		if (distrib(MyRand::gener) == 0) {
			for (auto& r : roots) {
				r++;
			}
		}
	}

	return roots;
}

Mail Student::SendMail(const QuadrEq& task, const std::vector<double>& roots) {
	return Mail(task, roots, surname, name);
}

