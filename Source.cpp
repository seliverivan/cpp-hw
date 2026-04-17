#include "Teacher.h"
#include <iostream>
#include <fstream>


std::vector<std::string> ReadTxt(std::string& filename) {

	std::ifstream File(filename);
	std::vector<std::string> lines;

	if (!File.is_open()) {
		return lines;
	}

	std::string line;
	while (std::getline(File, line)) {
		if (line.size() != 0) {
			lines.push_back(line);
		}
	}
	return lines;
}

std::vector<QuadrEq> ReadEquasions(std::string& filename) {

	std::vector<std::string> EqLines = ReadTxt(filename);
	std::vector<QuadrEq> Equasions;

	for (auto& eqline : EqLines) {
		QuadrEq Equasion(eqline);
		Equasions.push_back(Equasion);
	}

	return Equasions;
}

void StartStudy(Teacher& T, std::vector<QuadrEq>& Equasions) {
	
	std::cout << "Список комманд:\n1 - выдать уравнение\n2 - проверить задания\n3 - напечатать таблицу\nЛюбое другое - закончить работу\n";
	int i;
	std::uniform_int_distribution<> distrib(1, Equasions.size());

	while(true) {
		std::cout << "Введите комманду:";
		std::cin >> i;
		switch (i)
		{
		case 1:
			T.giveTasks(Equasions[distrib(MyRand::gener)-1]);
			break;
		case 2:
			T.checkMailBox();
			break;
		case 3:
			T.printTable();
			break;
		default:
			return;
		}
	}
}

void main(){

	std::string EquasionsFile = "Equasions.txt";
	std::vector<QuadrEq> Equasions = ReadEquasions(EquasionsFile);

	std::string StudLinesFile = "Students.txt";
	std::vector<std::string> StudLines = ReadTxt(StudLinesFile);

	Teacher Kozhevnikov(StudLines);

	setlocale(LC_ALL, "Russian");

	StartStudy(Kozhevnikov, Equasions);
}
