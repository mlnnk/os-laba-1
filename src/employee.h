#pragma once
#include <fstream>
#include <vector>
#include <string>


struct employee
{
	int num;
	char name[10];
	double hours;
	friend std::istream& operator >> (std::istream& in, employee& emp);
	friend std::ostream& operator << (std::ostream& out, const employee& emp);
	bool readBinary(std::ifstream& in);
};







