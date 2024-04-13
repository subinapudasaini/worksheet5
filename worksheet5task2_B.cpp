#include <iostream>
#include <fstream>

using namespace std;

const int MAX_NAME_LENGTH = 150;

struct Employee {
    char name[MAX_NAME_LENGTH];
    int taxNumber;
    double salary;
};

int main() {
    double salaryThreshold;
    cout << "Enter the salary threshold: ";
    cin >> salaryThreshold;

    ifstream inFile("test.bin", ios::binary);
    if (!inFile) {
        cout << "Error opening file for reading.\n";
        return 1;
    }

    ofstream outFile("data.bin", ios::binary);
    if (!outFile) {
        cout << "Error opening file for writing.\n";
        inFile.close();
        return 1;
    }

    int employeeCount = 0;
    double totalSalary = 0.0;
    Employee employee;
    while (inFile.read(reinterpret_cast<char*>(&employee), sizeof(Employee))) {
        if (employee.salary > salaryThreshold) {
            outFile.write(reinterpret_cast<char*>(&employee), sizeof(Employee));
            totalSalary += employee.salary;
            employeeCount++;
        }
    }

    inFile.close();
    outFile.close();

    cout << "Filtered employee data written to data.bin successfully.\n";

    if (employeeCount > 0) {
        double averageSalary = totalSalary / employeeCount;
        cout << "Average salary of employees in data.bin: $" << averageSalary << endl;
    } else {
        cout << "No employees meet the salary threshold.\n";
    }

    return 0;
}
