
#include <iostream>
#include <string>

#include "employee.h"
#include <Windows.h>
#include <conio.h>

using namespace std;
int main(int argc, char* argv[])
{

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    using namespace std;
    if (argc != 4) {
        cout << "неправильное количество аргументов";
        return 1;
    }
    string binFileName = argv[1];
    string OutFileName = argv[2];
    int wage = stoi(argv[3]);

    try {
        ifstream inFile( binFileName, ios::binary);
        if (!inFile.is_open()) {
            throw runtime_error("не удалось открыть файл");
        }
        employee e;

        ofstream outFile(OutFileName);
        if (!outFile.is_open()) {
            throw runtime_error("не удалось создать файл");
        }

        outFile << "Отчет по файлу «" <<binFileName<<"».\n" << "Номер сотрудника, имя сотрудника, часы, зарплата.\n";
        while (e.readBinary(inFile)) {
            outFile << e << e.hours * wage << '\n';

        }




        outFile.close();
        inFile.close();
    }
    catch (const exception& ex) {
        cerr << ex.what() << "\n";
        return 3;
    }





}
