#pragma once

#include <vector>
#include <string>

class QuadrEq {
private:
	double a;
	double b;
	double c;

public:

	QuadrEq() = default;

	QuadrEq(std::string& coef);

	std::vector<double> solveEq();

	~QuadrEq() = default;
};
