#include "department.h"

#include <iomanip>
#include <sstream>
#include <utility>

Department::Department()
    : departmentID(""), departmentName(""), location(""), budget(0.0) {}

Department::Department(std::string departmentID, std::string departmentName,
                       std::string location, double budget)
    : departmentID(std::move(departmentID)),
      departmentName(std::move(departmentName)),
      location(std::move(location)),
      budget(budget) {}

std::string Department::getDepartmentID() const { return departmentID; }
std::string Department::getDepartmentName() const { return departmentName; }
std::string Department::getLocation() const { return location; }
double Department::getBudget() const { return budget; }

void Department::setDepartmentID(const std::string& value) { departmentID = value; }
void Department::setDepartmentName(const std::string& value) { departmentName = value; }
void Department::setLocation(const std::string& value) { location = value; }
void Department::setBudget(double value) { budget = value; }

std::string Department::toString() const {
    std::ostringstream output;
    output << departmentID << " | " << departmentName << " | " << location
           << " | " << std::fixed << std::setprecision(2) << budget;
    return output.str();
}