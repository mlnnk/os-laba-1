#include "employee.h"
#include <iostream>
#include <string>

using namespace std;

istream& operator >> (istream& in, employee& emp) {
	string tmpName;
	in >> emp.num;
	in >> tmpName;
	if (tmpName.length() > 10)
		throw invalid_argument("Имя должно быть меньше 10 символов");
	if (emp.num < 0)
		throw invalid_argument("Номер должен быть натуральным числом \n");

	strcpy_s(emp.name, sizeof(emp.name), tmpName.c_str());
	in >> emp.hours;

	if (emp.hours < 0)
		throw invalid_argument("Время работы должено быть положительным числом \n");
	return in;
};
ostream& operator << (ostream& out, const employee& emp) {
	out << emp.num << ' ' << emp.name << ' ' << emp.hours << ' ';
	return out;
};
bool employee::readBinary(ifstream& in) {
	int n; double h;
	char tmpname[10];
	if (!in.read(reinterpret_cast<char*>(&n), sizeof(n))) return false;
	if (!in.read(tmpname, sizeof(tmpname))) return false;
	if (!in.read(reinterpret_cast<char*>(&h), sizeof(h))) return false;

	num = n;
	strcpy_s(name, sizeof(name), tmpname);
	hours = h;

	return true;
};