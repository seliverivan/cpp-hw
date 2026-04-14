#include "QuadrEq.h"

QuadrEq::QuadrEq() = default;

QuadrEq::QuadrEq(std::string& coef) {

	int firstSpace = coef.find(" ", 0);
	int secondSpace = coef.find(" ", firstSpace + 1);

	a = std::stod(coef.substr(0, firstSpace));
	b = std::stod(coef.substr(firstSpace + 1, secondSpace - firstSpace - 1));
	c = std::stod(coef.substr(secondSpace + 1));
}

std::vector<double> QuadrEq::solveEq() {

	std::vector<double> roots;
	if (a != 0) {
		double d = b * b - 4 * a * c;
		if (d > 0) {
			roots.push_back((-b + sqrt(d)) / 2 / a);
			roots.push_back((-b - sqrt(d)) / 2 / a);
		}
		else if (d == 0) {
			roots.push_back(-b / 2 / a);
		}
		else {
			roots.clear();
		}
	}
	return roots;
}

QuadrEq::~QuadrEq() = default;