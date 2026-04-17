#include "Mail.h"

Mail::Mail(const QuadrEq& t, const std::vector<double>& r, std::string& sn, std::string& n) {

	task = t;
	roots = r;
	surname = sn;
	name = n;

}

std::vector<double> Mail::getRoots() {
	return roots;
};

QuadrEq Mail::getTask() {
	return task;
};

std::string Mail::getName() {
	return name;
};

std::string Mail::getSurname() {
	return surname;
};
