#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_EMPLOYEES = 50;
const int MAX_NAME_LENGTH = 150;

struct Employee {
    char name[MAX_NAME_LENGTH];
    int taxNumber;
    double salary;
};

int main() {
    Employee employees[MAX_EMPLOYEES];
    int employeeCount = 0;


    cout << "Enter employee data (name, tax number, salary) or 'fin' to finish:\n";
    while (employeeCount < MAX_EMPLOYEES) {
        cout << "Employee " << (employeeCount + 1) << ":\n";


        cout << "Name: ";
        cin.getline(employees[employeeCount].name, MAX_NAME_LENGTH);
        if (strcmp(employees[employeeCount].name, "fin") == 0) {
            break;
        }

        cout << "Tax Number: ";
        cin >> employees[employeeCount].taxNumber;


        cout << "Salary: ";
        cin >> employees[employeeCount].salary;

        cin.ignore();

        employeeCount++;
    }


    ofstream outFile("test.bin", ios::binary);
    if (!outFile) {
        cout << "Error opening file for writing.\n";
        return 1;
    }
    outFile.write(reinterpret_cast<char*>(&employees), sizeof(Employee) * employeeCount);
    outFile.close();

    cout << "Employee data written to test.bin successfully.\n";

    return 0;
}
