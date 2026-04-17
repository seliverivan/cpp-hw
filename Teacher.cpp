#include "Teacher.h"
#include <iostream>

Teacher::Teacher(std::vector<std::string>& StudLines) {

	std::uniform_int_distribution<> distrib(0, 2);
	for (auto& stline : StudLines) {
		Student st(distrib(MyRand::gener), stline);
		Group.push_back(st);
	}
}

void Teacher::addStudent(Student& s) {
	Group.push_back(s);
}

void Teacher::giveTasks(QuadrEq& task) {

	for (int i = 0; i < Group.size(); i++) {
		MailBox.push_back(Group[i].SendMail(task, Group[i].SolveTask(task)));
	}

}

int Teacher::findSt(std::string& n, std::string& sn) {
	int i = 0;
	while (i < Group.size() && (Group[i].getName() != n || Group[i].getSurName() != sn)) {
		++i;
	}
	if (i < Group.size()) {
		return i;
	}
	else {
		return -1;
	}
}

void Teacher::checkMailBox() {

	for (auto& mail : MailBox) {
		if (mail.getRoots() == mail.getTask().solveEq()) {
			std::string n = mail.getName();
			std::string sn = mail.getSurname();
			int i = findSt(n , sn);
			if (i != -1) {
				Group[i].addPoint();
			}
		}
	}
	MailBox.clear();
}

void Teacher::printTable() {
	for (int i = 0; i < Group.size(); i++) {
		std::cout << Group[i].getSurName() << " " << Group[i].getName() << " " << Group[i].getPoints() << "\n";
	}
}
