#include "employeeList.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <sstream>

/*
 author:  hoangductuyen
 28/11/2026
 precondition:  khai báo class employeeList
*/
namespace {
    // Removes whitespace around a field read from the console or a file.
    std::string trim(const std::string& value) {
        const std::string whitespace = " \t\r\n";
        size_t start = value.find_first_not_of(whitespace);
        if (start == std::string::npos) return "";
        size_t end = value.find_last_not_of(whitespace);
        return value.substr(start, end - start + 1);
    }

    // Splits a delimited record and trims each resulting field.
    std::vector<std::string> split(const std::string& line, char delimiter) {
        std::vector<std::string> fields;
        std::stringstream input(line);
        std::string field;
        while (std::getline(input, field, delimiter))
            fields.push_back(trim(field));
        return fields;
    }

    // Prompts repeatedly until the user provides a non-empty value.
    std::string readRequired(const std::string& label) {
        std::string value;
        do {
            std::cout << label;
            std::getline(std::cin, value);
            value = trim(value);
            if (value.empty()) std::cout << "This field cannot be empty.\n";
        } while (value.empty());
        return value;
    }

    // Reads a non-negative number and rejects malformed input.
    double readPositiveDouble(const std::string& label) {
        double value;
        std::string input;
        do {
            std::cout << label;
            std::getline(std::cin, input);
            std::stringstream parser(input);
            if (parser >> value && parser.eof() && value >= 0) return value;
            std::cout << "Enter a valid number greater than or equal to zero.\n";
        } while (true);
    }

    // Reads and validates a yes/no confirmation.
    bool confirm(const std::string& message) {
        std::string answer;
        do {
            std::cout << message << " (y/n): ";
            std::getline(std::cin, answer);
            answer = trim(answer);
            if (answer == "y" || answer == "Y") return true;
            if (answer == "n" || answer == "N") return false;
            std::cout << "Enter y or n.\n";
        } while (true);
    }

    // Converts a string to lowercase for case-insensitive department-name matching.
    std::string toLower(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(),
            [](unsigned char character) {
                return static_cast<char>(std::tolower(character));
            });
        return value;
    }
}

// Khởi tạo danh sách nhân viên, liên kết với danh sách phòng ban.
EmployeeList::EmployeeList(DepartmentList& departmentList)
    : EntityList<Employee>(), departmentList(departmentList) {}

// Đọc tệp: mã NV|họ tên|chức vụ|mã phòng ban|lương.
bool EmployeeList::loadFromFile(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) throw std::runtime_error("Could not open employee file: " + filename);

    itemArr.clear();
    std::string line;
    while (std::getline(input, line)) {
        if (trim(line).empty()) continue;
        std::vector<std::string> fields = split(line, '|');
        if (fields.size() != 5)
            throw std::runtime_error("Invalid record format in employee file.");

        double salary = 0;
        std::stringstream parser(fields[4]);
        if (!(parser >> salary) || !parser.eof() || salary < 0)
            throw std::runtime_error("Invalid employee salary.");
        if (searchID(fields[0]) != -1)
            throw std::runtime_error("Duplicate employee ID: " + fields[0]);

        // Mã phòng ban phải tồn tại trong danh sách phòng ban.
        int index = departmentList.searchID(fields[3]);
        if (index < 0)
            throw std::runtime_error("Unknown department ID: " + fields[3]);

        itemArr.emplace_back(fields[0], departmentList.getDepartment(index),
            fields[1], fields[2], salary);
    }

    hasLoadFromFile = true;
    hasChangeNotUpdated = false;
    return true;
}

// Ghi danh sách nhân viên vào tệp, cùng định dạng với khi đọc.
bool EmployeeList::saveToFile(const std::string& filename) {
    std::ofstream output(filename);
    if (!output) return false;
    for (const Employee& employee : itemArr) {
        output << employee.getEmployeeID() << '|'
            << employee.getFullName() << '|'
            << employee.getPosition() << '|'
            << employee.getDepartment().getDepartmentID() << '|'
            << std::fixed << std::setprecision(2) << employee.getSalary() << '\n';
    }
    output.close();
    if (!output) return false;
    hasChangeNotUpdated = false;
    return true;
}

// Trả về vị trí của nhân viên theo mã, hoặc -1 nếu không có.
int EmployeeList::searchID(const std::string& id) {
    for (size_t i = 0; i < itemArr.size(); ++i)
        if (itemArr[i].getEmployeeID() == id) return static_cast<int>(i);
    return -1;
}

// Thêm nhân viên mới, không cho trùng mã.
void EmployeeList::addEmployee() {
    std::string id = readRequired("Employee ID: ");
    if (searchID(id) >= 0) {
        std::cout << "Employee ID already exists.\n";
        return;
    }
    Department department = departmentList.getUserChoice();
    if (department.getDepartmentID().empty()) {
        std::cout << "Employee was not added.\n";
        return;
    }
    std::string name = readRequired("Full Name: ");
    std::string position = readRequired("Position: ");
    double salary = readPositiveDouble("Salary: ");
    itemArr.emplace_back(id, department, name, position, salary);
    hasChangeNotUpdated = true;
    std::cout << "Employee added.\n";
}

// Xóa nhân viên sau khi người dùng xác nhận.
bool EmployeeList::removeEmployee() {
    std::string id = readRequired("Enter the employee ID to remove: ");
    int index = searchID(id);
    if (index < 0) {
        std::cout << "Employee not found.\n";
        return false;
    }
    std::cout << itemArr[index].toString() << '\n';
    if (!confirm("Confirm employee deletion?")) return false;
    itemArr.erase(itemArr.begin() + index);
    hasChangeNotUpdated = true;
    std::cout << "Employee removed.\n";
    return true;
}

// Cập nhật nhân viên sau khi người dùng xem thay đổi và xác nhận.
bool EmployeeList::updateEmployee() {
    std::string id = readRequired("Enter the employee ID to update: ");
    int index = searchID(id);
    if (index < 0) {
        std::cout << "Employee not found.\n";
        return false;
    }
    Department department = departmentList.getUserChoice();
    if (department.getDepartmentID().empty()) {
        std::cout << "Update cancelled.\n";
        return false;
    }
    std::string name = readRequired("New full name: ");
    std::string position = readRequired("New position: ");
    double salary = readPositiveDouble("New salary: ");

    Employee after(id, department, name, position, salary);
    std::cout << "\nBefore: " << itemArr[index].toString()
        << "\nAfter:  " << after.toString() << '\n';
    if (!confirm("Confirm employee update?")) return false;

    itemArr[index] = after;
    hasChangeNotUpdated = true;
    std::cout << "Employee updated.\n";
    return true;
}

// In danh sách nhân viên theo thứ tự mã, không làm đổi dữ liệu gốc.
void EmployeeList::listEmployees() const {
    if (itemArr.empty()) {
        std::cout << "There are no employees.\n";
        return;
    }
    std::vector<Employee> sorted = itemArr;
    std::sort(sorted.begin(), sorted.end());
    for (const Employee& employee : sorted)
        std::cout << employee.toString() << '\n';
}

// In nhân viên theo tên phòng ban, không phân biệt hoa thường.
void EmployeeList::printBasedDepartmentName() {
    std::string name = toLower(readRequired("Enter department name: "));
    bool found = false;
    for (const Employee& employee : itemArr) {
        if (toLower(employee.getDepartment().getDepartmentName()) == name) {
            std::cout << employee.toString() << '\n';
            found = true;
        }
    }
    if (!found) std::cout << "No employees found in that department.\n";
}

// Đếm số nhân viên thuộc một phòng ban.
size_t EmployeeList::countByDepartment(const std::string& departmentID) const {
    size_t count = 0;
    for (const Employee& employee : itemArr)
        if (employee.getDepartment().getDepartmentID() == departmentID) ++count;
    return count;
}

// Chuyển tất cả nhân viên từ một phòng ban sang phòng ban khác.
void EmployeeList::moveDepartment(const std::string& fromID, const Department& target) {
    for (Employee& employee : itemArr) {
        if (employee.getDepartment().getDepartmentID() == fromID) {
            employee.setDepartment(target);
            hasChangeNotUpdated = true;
        }
    }
}

// Xóa tất cả nhân viên thuộc một phòng ban.
void EmployeeList::removeByDepartment(const std::string& departmentID) {
    auto newEnd = std::remove_if(itemArr.begin(), itemArr.end(),
        [&departmentID](const Employee& employee) {
            return employee.getDepartment().getDepartmentID() == departmentID;
        });
    if (newEnd == itemArr.end()) return;
    itemArr.erase(newEnd, itemArr.end());
    hasChangeNotUpdated = true;
}

// Cập nhật thông tin phòng ban đang lưu trong từng nhân viên.
void EmployeeList::synchronizeDepartment(const Department& updatedDepartment) {
    for (Employee& employee : itemArr) {
        if (employee.getDepartment().getDepartmentID() ==
            updatedDepartment.getDepartmentID()) {
            // Tệp nhân viên chỉ lưu mã phòng ban nên không cần đánh dấu thay đổi.
            employee.setDepartment(updatedDepartment);
        }
    }
}