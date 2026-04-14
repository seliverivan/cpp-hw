#pragma once

#include <vector>
#include <string>

class QuadrEq {
public:

	double a;
	double b;
	double c;

	QuadrEq();

	QuadrEq(std::string& coef);

	std::vector<double> solveEq();

	~QuadrEq();
};
