#pragma once
#include "QuadrEq.h"

class Mail {
private:
	QuadrEq task;
	std::vector<double> roots;
	std::string surname;
	std::string name;

public:

	Mail() = default;

	Mail(const QuadrEq& t, const std::vector<double>& r, std::string& sn, std::string& n);

	std::vector<double> getRoots();

	QuadrEq getTask();

	std::string getName();

	std::string getSurname();

	~Mail() = default;
};
