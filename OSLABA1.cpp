
#include <iostream>
#include <string>

#include "employee.h"
#include <Windows.h>
#include <conio.h>
#include <exception>
using std::cin;
using std::cout;
using std::string;
using std::ios;
using std::ifstream;
using std::cerr;
using std::to_string;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    string BinFilename;

    int numberOfRecords;

    cout << "Введите имя бинарного файла\n";
    cin >> BinFilename;

    cout << "Введите число записей файла\n";
    
    while (true) {
        cin >> numberOfRecords;
        if (cin&& numberOfRecords>0) break;
        else {
            cin.clear();
            cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            cerr << "Нужно ввести натуральное число\n";
        }

    }
    

    string Creator = "Creator.exe " + BinFilename + " " + to_string(numberOfRecords);
    

    STARTUPINFO si1;
    PROCESS_INFORMATION pi1;
    ZeroMemory(&si1, sizeof(si1));
    si1.cb = sizeof(si1);
    ZeroMemory(&pi1, sizeof(pi1));
    LPSTR CreatorCommandLine = Creator.data();
    if (!CreateProcess(NULL, CreatorCommandLine, NULL, NULL, FALSE,
        CREATE_NEW_CONSOLE, NULL, NULL, &si1, &pi1)) {
        cout << "Не удалось создать creator\n";
    }
    WaitForSingleObject(pi1.hProcess, INFINITE);
    CloseHandle(pi1.hThread);
    CloseHandle(pi1.hProcess);

    ifstream inFile(BinFilename, ios::binary);



    for (int i = 0; i < numberOfRecords; i++) {

        employee tmp;
        tmp.readBinary(inFile);
        cout << tmp << '\n';;
    }
   
    string ReportFilename;
    int wage;
    cout << "Введите имя файла с отчетом\n";
    cin >> ReportFilename;
    cout << "Введите зп\n";


    while (true) {
        cin >> wage;
        if (cin && wage > 0) break;
        else {
            cin.clear();
            cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            cerr << "Нужно ввести натуральное число\n";
        }

    }


    STARTUPINFO si2;
    PROCESS_INFORMATION pi2;
    ZeroMemory(&si2, sizeof(si2));
    si2.cb = sizeof(si2);
    ZeroMemory(&pi2, sizeof(pi2));
    string Reporter = "Reporter.exe " + BinFilename + " " + ReportFilename + " " + to_string(wage);
    
    LPSTR ReporterCommandLine = Reporter.data();
    if (!CreateProcess(NULL, ReporterCommandLine, NULL, NULL, FALSE,
        NULL, NULL, NULL, &si2, &pi2)) {
        cout << "Не удалось создать reporter\n";
    }
    WaitForSingleObject(pi2.hProcess, INFINITE);
    CloseHandle(pi2.hThread);
    CloseHandle(pi2.hProcess);
    string out;
    ifstream report(ReportFilename);
    while (getline(report, out)) {
        cout << out << '\n';
    }




    cout << "введите любую клавишу чтобы выйти\n";

    _getch();
    return 0;
}

