

#include <iostream>
#include <windows.h>
#include <string>
#include "employee.h"
#include <exception>
#include <limits>

using std::cout;
using std::cin;
using std::string;
using std::ofstream;
using std::exception;
using std::ios; 
using std::runtime_error;
using std::length_error;
using std::cerr;
using std::stoi;
using std::invalid_argument;

int main(int argc, char* argv[])
{

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    
    if (argc != 3) {
        cout << "неправильное количество аргументов";
        return 1;
    }

    string binFileName = argv[1];
    int recordCount = 0;
    try {
        recordCount = stoi(argv[2]);
        if (recordCount <= 0)
            throw runtime_error("нет записей");

    }
    catch (const exception& ex) {
        cerr << ex.what() << "\n";
        return 2;
    }

    try {
        ofstream outFile(binFileName, ios::binary | ios::trunc);
        if (!outFile.is_open()) {
            throw runtime_error("не удалось создать файл");
        }
        employee e;

        for (int i = 0; i < recordCount; ++i) {
            cout << "\n";
            cout << "Введите номер, имя и часы" << "\n";

            try {

                cin >> e;
                if (!cin) {

                    cin.clear();
                    cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');

                    throw invalid_argument("ошибка ввода");
                }
                outFile.write(reinterpret_cast<const char*>(&e.num), sizeof(e.num));
                outFile.write(e.name, sizeof(e.name));
                outFile.write(reinterpret_cast<const char*>(&e.hours), sizeof(e.hours));

                cout << "Добавлена запись\n";
            }
            catch (const invalid_argument& ex) {
                cerr << ex.what() << "\n" << "Введите запись еще раз";
                i--;
            }
        }
        outFile.close();
    }
    catch (const runtime_error& ex) {
        cerr << ex.what() << "\n";
        return 3;
    }


    return 0;

}

