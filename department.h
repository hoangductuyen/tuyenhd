#pragma once

#include <string>

// Stores a department's identity, location, and salary budget.
class Department {
private:
    std::string departmentID;
    std::string departmentName;
    std::string location;
    double budget;

public:
    // Creates an empty department with a zero budget.
    Department();
    // Creates a department with the supplied field values.
    Department(std::string departmentID, std::string departmentName,
               std::string location, double budget);

    // Returns the department identifier.
    std::string getDepartmentID() const;
    // Returns the department name.
    std::string getDepartmentName() const;
    // Returns the department location.
    std::string getLocation() const;
    // Returns the department salary budget.
    double getBudget() const;

    // Replaces the department identifier.
    void setDepartmentID(const std::string& departmentID);
    // Replaces the department name.
    void setDepartmentName(const std::string& departmentName);
    // Replaces the department location.
    void setLocation(const std::string& location);
    // Replaces the department salary budget.
    void setBudget(double budget);

    // Formats the department fields as a readable delimited line.
    std::string toString() const;
};
