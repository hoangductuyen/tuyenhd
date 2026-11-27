#include "employeeManager.h"

#include "departmentList.h"
#include "employeeList.h"
#include "menu.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace {
    // Xóa khoảng trắng ở đầu và cuối dữ liệu người dùng nhập.
    std::string trim(const std::string& value) {
        const std::string whitespace = " \t\r\n";
        size_t start = value.find_first_not_of(whitespace);
        if (start == std::string::npos) return "";
        size_t end = value.find_last_not_of(whitespace);
        return value.substr(start, end - start + 1);
    }

    // Đọc câu trả lời y/n, hỏi lại cho đến khi hợp lệ.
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

    // Đọc một dòng không rỗng, đã xóa khoảng trắng thừa ở hai đầu.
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

    void loadFromFile(DepartmentList& departmentList, EmployeeList& employeeList) {
        try {
            departmentList.loadFromFile("department.txt");
        }
        catch (const std::exception& error) {
            std::cout << "Error loading department.txt: " << error.what() << '\n';
        }

        try {
            employeeList.loadFromFile("employee.txt");
        }
        catch (const std::exception& error) {
            std::cout << "Error loading employee.txt: " << error.what() << '\n';
        }
    }

    void saveToFile(DepartmentList& departmentList, EmployeeList& employeeList) {
        if (departmentList.hasUnsavedChanges() &&
            !departmentList.saveToFile("department.txt"))
            std::cout << "Could not save department.txt.\n";
        if (employeeList.hasUnsavedChanges() &&
            !employeeList.saveToFile("employee.txt"))
            std::cout << "Could not save employee.txt.\n";
    }
}

// Xử lý các chức năng trong menu và hỏi xác nhận trước khi thoát.
bool EmployeeManager::run(DepartmentList& departmentList, EmployeeList& employeeList) {
    const std::vector<std::string> options = {
        "Exit",
        "List all Department",
        "Add a new Department",
        "Search Department by ID",
        "Update Department",
        "Remove Department",
        "Save Department to department.txt",
        "List all Employee",
        "Search employees by department name",
        "Add a new Employee",
        "Update Employee",
        "Remove Employee",
        "Save Employee to employee.txt"
    };

    Menu menu;
    while (true) {
        int choice = menu.int_getChoice(options);
        if (choice == 0) {
            const bool shouldSave =
                (departmentList.hasUnsavedChanges() || employeeList.hasUnsavedChanges()) &&
                confirm("There are unsaved changes. Save before exiting?");
            if (!confirm("Confirm exit?")) continue;
            return shouldSave;
        }

        switch (choice) {
        case 1: departmentList.listDepartments(); break;
        case 2: departmentList.addDepartment(); break;
        case 3: {
            std::string id = readRequired("Enter department ID: ");
            int index = departmentList.searchID(id);
            if (index >= 0)
                std::cout << departmentList.getDepartment(index).toString() << '\n';
            else
                std::cout << "Department not found.\n";
            break;
        }
        case 4: departmentList.updateDepartment(employeeList); break;
        case 5: {
            std::string id = readRequired("Enter the department ID to remove: ");
            departmentList.removeDepartment(id, employeeList);
            break;
        }
        case 6:
            std::cout << (departmentList.saveToFile("department.txt")
                ? "Saved department.txt.\n"
                : "Could not save department.txt.\n");
            break;
        case 7: employeeList.listEmployees(); break;
        case 8: employeeList.printBasedDepartmentName(); break;
        case 9: employeeList.addEmployee(); break;
        case 10: employeeList.updateEmployee(); break;
        case 11: employeeList.removeEmployee(); break;
        case 12:
            std::cout << (employeeList.saveToFile("employee.txt")
                ? "Saved employee.txt.\n"
                : "Could not save employee.txt.\n");
            break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}

// Nạp dữ liệu đã lưu, chạy menu và lưu khi người dùng yêu cầu lúc thoát.
int main() {
    DepartmentList departmentList;
    EmployeeList employeeList(departmentList);
    EmployeeManager manager;

    loadFromFile(departmentList, employeeList);

    if (manager.run(departmentList, employeeList))
        saveToFile(departmentList, employeeList);

    return 0;
}