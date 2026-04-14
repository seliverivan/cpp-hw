#include "Mail.h"

Mail::Mail() = default;

Mail::Mail(const QuadrEq& t, const std::vector<double>& r, std::string& sn, std::string& n) {

	task = t;
	roots = r;
	surname = sn;
	name = n;

}

Mail::~Mail() = default;