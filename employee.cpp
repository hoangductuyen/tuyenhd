#include "employee.h"

#include <iomanip>
#include <sstream>
#include <utility>

Employee::Employee()
    : employeeID(""), department(), fullName(""), position(""), salary(0.0) {}

Employee::Employee(std::string employeeID, Department department,
                   std::string fullName, std::string position, double salary)
    : employeeID(std::move(employeeID)),
      department(std::move(department)),
      fullName(std::move(fullName)),
      position(std::move(position)),
      salary(salary) {}

std::string Employee::getEmployeeID() const { return employeeID; }
Department Employee::getDepartment() const { return department; }
std::string Employee::getFullName() const { return fullName; }
std::string Employee::getPosition() const { return position; }
double Employee::getSalary() const { return salary; }

void Employee::setEmployeeID(const std::string& value) { employeeID = value; }
void Employee::setDepartment(const Department& value) { department = value; }
void Employee::setFullName(const std::string& value) { fullName = value; }
void Employee::setPosition(const std::string& value) { position = value; }
void Employee::setSalary(double value) { salary = value; }

std::string Employee::toString() const {
    std::ostringstream output;
    output << employeeID << " | " << fullName << " | " << position
           << " | " << department.getDepartmentID()
           << " | " << department.getDepartmentName()
           << " | " << std::fixed << std::setprecision(2) << salary;
    return output.str();
}

bool Employee::operator<(const Employee& other) const {
    return employeeID < other.employeeID;
}