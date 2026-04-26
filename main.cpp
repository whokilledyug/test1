#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

struct Employee {
    int id;
    string name;
    string department;
    double basicSalary;
    double hoursWorked;
    double overtimeHours;
};

double calculateGross(double basic, double hours, double overtime) {
    double hourlyRate = basic / 160.0;
    double overtimePay = hourlyRate * 1.5 * overtime;
    double hra = basic * 0.20;
    double da  = basic * 0.10;
    return basic + hra + da + overtimePay;
}

void calculateDeductions(double gross, double &tax, double &pf, double &total) {
    pf  = gross * 0.12;
    if (gross > 50000)      tax = gross * 0.20;
    else if (gross > 25000) tax = gross * 0.10;
    else                    tax = gross * 0.05;
    total = pf + tax;
}

void saveToFile(const Employee &e) {
    ofstream f("employees.txt", ios::app);
    if (!f) { cerr << "Cannot open file.\n"; return; }
    double gross = calculateGross(e.basicSalary, e.hoursWorked, e.overtimeHours);
    double tax, pf, deductions;
    calculateDeductions(gross, tax, pf, deductions);
    double net = gross - deductions;

    f << e.id << "|" << e.name << "|" << e.department << "|"
      << e.basicSalary << "|" << e.hoursWorked << "|" << e.overtimeHours << "|"
      << gross << "|" << pf << "|" << tax << "|" << net << "\n";
    f.close();
}

vector<Employee> loadEmployees() {
    vector<Employee> list;
    ifstream f("employees.txt");
    if (!f) return list;
    string line;
    while (getline(f, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string tok;
        Employee e;
        vector<string> fields;
        while (getline(ss, tok, '|')) fields.push_back(tok);
        if (fields.size() < 6) continue;
        e.id           = stoi(fields[0]);
        e.name         = fields[1];
        e.department   = fields[2];
        e.basicSalary  = stod(fields[3]);
        e.hoursWorked  = stod(fields[4]);
        e.overtimeHours= stod(fields[5]);
        list.push_back(e);
    }
    return list;
}

void printSlip(const Employee &e) {
    double gross = calculateGross(e.basicSalary, e.hoursWorked, e.overtimeHours);
    double tax, pf, deductions;
    calculateDeductions(gross, tax, pf, deductions);
    double net = gross - deductions;

    cout << "\n========================================\n";
    cout << "         EMPLOYEE PAYSLIP               \n";
    cout << "========================================\n";
    cout << left << setw(20) << "Employee ID:"   << e.id          << "\n";
    cout << left << setw(20) << "Name:"          << e.name        << "\n";
    cout << left << setw(20) << "Department:"    << e.department  << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(20) << "Basic Salary:"  << fixed << setprecision(2) << e.basicSalary   << "\n";
    cout << left << setw(20) << "HRA (20%):"     << e.basicSalary * 0.20                        << "\n";
    cout << left << setw(20) << "DA (10%):"      << e.basicSalary * 0.10                        << "\n";
    double hourlyRate = e.basicSalary / 160.0;
    cout << left << setw(20) << "Overtime Pay:"  << hourlyRate * 1.5 * e.overtimeHours          << "\n";
    cout << left << setw(20) << "Gross Salary:"  << gross                                       << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(20) << "PF (12%):"      << pf   << "\n";
    cout << left << setw(20) << "Income Tax:"    << tax  << "\n";
    cout << left << setw(20) << "Total Deductions:" << deductions                               << "\n";
    cout << "========================================\n";
    cout << left << setw(20) << "NET SALARY:"    << net  << "\n";
    cout << "========================================\n";
}

void addEmployee() {
    Employee e;
    cout << "\n--- Add New Employee ---\n";
    cout << "Employee ID: "; cin >> e.id;
    cin.ignore();
    cout << "Name: "; getline(cin, e.name);
    cout << "Department: "; getline(cin, e.department);
    cout << "Basic Salary: "; cin >> e.basicSalary;
    cout << "Hours Worked this month: "; cin >> e.hoursWorked;
    cout << "Overtime Hours: "; cin >> e.overtimeHours;
    saveToFile(e);
    cout << "\nEmployee added successfully!\n";
    printSlip(e);
}

void viewAllEmployees() {
    vector<Employee> list = loadEmployees();
    if (list.empty()) { cout << "\nNo employees found.\n"; return; }
    cout << "\n" << left
         << setw(6)  << "ID"
         << setw(20) << "Name"
         << setw(15) << "Department"
         << setw(12) << "Basic"
         << setw(12) << "Gross"
         << setw(12) << "Net Pay"
         << "\n";
    cout << string(77, '-') << "\n";
    for (auto &e : list) {
        double gross = calculateGross(e.basicSalary, e.hoursWorked, e.overtimeHours);
        double tax, pf, ded;
        calculateDeductions(gross, tax, pf, ded);
        cout << left
             << setw(6)  << e.id
             << setw(20) << e.name
             << setw(15) << e.department
             << setw(12) << fixed << setprecision(2) << e.basicSalary
             << setw(12) << gross
             << setw(12) << gross - ded
             << "\n";
    }
}

void searchEmployee() {
    int sid;
    cout << "\nEnter Employee ID to search: "; cin >> sid;
    vector<Employee> list = loadEmployees();
    for (auto &e : list) {
        if (e.id == sid) { printSlip(e); return; }
    }
    cout << "Employee not found.\n";
}

int main() {
    int choice;
    cout << "=========================================\n";
    cout << "    EMPLOYEE PAYROLL MANAGEMENT SYSTEM   \n";
    cout << "=========================================\n";
    do {
        cout << "\n1. Add Employee\n2. View All Employees\n3. Search Employee Payslip\n4. Exit\n";
        cout << "Choice: "; cin >> choice;
        switch (choice) {
            case 1: addEmployee();      break;
            case 2: viewAllEmployees(); break;
            case 3: searchEmployee();   break;
            case 4: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);
    return 0;
}
