#pragma once
#include "QuadrEq.h"

class Mail {
public:

	QuadrEq task;
	std::vector<double> roots;
	std::string surname;
	std::string name;

	Mail();

	Mail(const QuadrEq& t, const std::vector<double>& r, std::string& sn, std::string& n);

	~Mail();
};