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
        while (std::getline(input, field, delimiter)) fields.push_back(trim(field));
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

    // Đọc và kiểm tra xác nhận y/n.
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
} //  namespace

// Khởi tạo danh sách phòng ban.
DepartmentList::DepartmentList() : EntityList<Department>() {}

// Truy cập danh sách phòng ban (cho phép thay đổi).
std::vector<Department>& DepartmentList::departments() { return itemArr; }

// Truy cập danh sách phòng ban (chỉ đọc).
const std::vector<Department>& DepartmentList::departments() const { return itemArr; }

// Returns the index of the department with the requested ID, or -1.
int DepartmentList::searchID(const std::string& id) {
    for (size_t i = 0; i < itemArr.size(); ++i)
        if (itemArr[i].getDepartmentID() == id) return static_cast<int>(i);
    return -1;
}

// Returns a department by index, using an empty value for invalid indexes.
Department DepartmentList::getDepartment(int index) const {
    if (index < 0 || index >= static_cast<int>(itemArr.size())) return Department();
    return itemArr[index];
}

// Trả về bản sao của tất cả phòng ban.
std::vector<Department> DepartmentList::getDepartments() const { return itemArr; }

// Thêm phòng ban mới, không cho trùng mã.
void DepartmentList::addDepartment() {
    std::string id = readRequired("Department ID: ");
    if (searchID(id) >= 0) {
        std::cout << "Department ID already exists.\n";
        return;
    }
    std::string name = readRequired("Department Name: ");
    std::string location = readRequired("Location: ");
    double budget = readPositiveDouble("Budget: ");
    itemArr.emplace_back(id, name, location, budget);
    hasChangeNotUpdated = true;
    std::cout << "Department added.\n";
}

// Cập nhật phòng ban sau khi người dùng xác nhận.
void DepartmentList::updateDepartment(EmployeeList& employeeList) {
    std::string id = readRequired("Enter the department ID to update: ");
    int index = searchID(id);
    if (index < 0) {
        std::cout << "Department not found.\n";
        return;
    }

    Department before = itemArr[index];
    std::string name = readRequired("New department name: ");
    std::string location = readRequired("New location: ");
    double budget = readPositiveDouble("New budget: ");

    Department after(id, name, location, budget);
    std::cout << "\nBefore: " << before.toString()
        << "\nAfter:  " << after.toString() << "\n";
    if (!confirm("Confirm department update?")) return;

    itemArr[index] = after;
    employeeList.synchronizeDepartment(after);
    hasChangeNotUpdated = true;
    std::cout << "Department updated.\n";
}

// In danh sách phòng ban.
void DepartmentList::listDepartments() const {
    if (itemArr.empty()) {
        std::cout << "There are no departments.\n";
        return;
    }
    for (const Department& department : itemArr)
        std::cout << department.toString() << '\n';
}

/*
 author:  hoangductuyen
 28/11/2026
 precondition:  bổ sung hàm getUserChoice()
*/
// Displays departments and returns the department selected by ID; entering 0 cancels.
Department DepartmentList::getUserChoice() {
    if (itemArr.empty()) {
        std::cout << "No departments available.\n";
        return Department();
    }

    std::cout << "Available departments:\n";
    for (const Department& department : itemArr)
        std::cout << department.toString() << '\n';

    std::string id;
    while (true) {
        std::cout << "Enter target department ID (0 to cancel): ";
        std::getline(std::cin, id);
        id = trim(id);

        if (id == "0") return Department();

        const int index = searchID(id);
        if (index >= 0) return itemArr[index];

        std::cout << "Department not found. Enter a valid ID or 0 to cancel.\n";
    }
}

/*
 author:  hoangductuyen
 28/11/2026
 precondition:  xoá phòng ban theo địa chỉ id
*/

// Xóa phòng ban sau khi xử lý các nhân viên đang thuộc phòng ban đó.
bool DepartmentList::removeDepartment(
    const std::string& id,
    EmployeeList& employeeList) {

    // Tìm vị trí phòng ban trong danh sách.
    int index = searchID(id);

    // Không tìm thấy phòng ban thì thông báo và kết thúc.
    if (index < 0) {
        std::cout << "Department not found.\n";
        return false;
    }

    // Nếu phòng ban có nhân viên, yêu cầu chọn cách xử lý họ.
    if (employeeList.countByDepartment(id) > 0) {
        std::cout << "This department has "
            << employeeList.countByDepartment(id)
            << " employee(s).\n";
        std::cout << "1. Move all employees to another department\n";
        std::cout << "2. Delete all employees in this department\n";
        std::cout << "0. Cancel\n";

        int choice = 0;
        std::string input;

        // Đọc lại cho đến khi người dùng nhập lựa chọn hợp lệ từ 0 đến 2.
        do {
            std::cout << "Enter your choice: ";
            std::getline(std::cin, input);

            // Dùng stringstream để kiểm tra đầu vào có phải số hợp lệ hay không.
            std::stringstream parser(input);
            if (parser >> choice &&
                parser.eof() &&
                (choice >= 0 && choice <= 2)) {
                break;
            }

            std::cout << "Invalid choice.\n";
        } while (true);

        // Người dùng chọn hủy.
        if (choice == 0) return false;

        if (choice == 1) {
            // Chọn phòng ban sẽ nhận các nhân viên được chuyển đến.
            Department target = getUserChoice();

            // Không tiếp tục nếu không chọn được phòng ban đích hợp lệ,
            // hoặc phòng ban đích chính là phòng ban đang xóa.
            if (target.getDepartmentID().empty() ||
                target.getDepartmentID() == id) {
                std::cout << "Cancelled because no valid target department was selected.\n";
                return false;
            }

            // Chuyển tất cả nhân viên sang phòng ban đích.
            employeeList.moveDepartment(id, target);
        }
        else {
            // Xóa tất cả nhân viên đang thuộc phòng ban này.
            employeeList.removeByDepartment(id);
        }
    }

    // Chỉ xóa phòng ban nếu người dùng xác nhận.
    if (!confirm("Confirm final deletion of department \"" + id + "\"?")) {
        return false;
    }

    // Xóa phòng ban khỏi danh sách.
    itemArr.erase(itemArr.begin() + index);

    // Đánh dấu danh sách đã thay đổi và cần được lưu lại.
    hasChangeNotUpdated = true;

    std::cout << "Department removed.\n";
    return true;
}
/*
 author:  hoangductuyen
 28/11/2026
 precondition:  đọc dữ liệu phòng ban
*/
// Đọc dữ liệu phòng ban từ tệp có các trường phân cách bằng dấu '|'.
bool DepartmentList::loadFromFile(const std::string& filename) {
    // Mở tệp để đọc.
    std::ifstream input(filename);

    // Báo lỗi nếu không mở được tệp.
    if (!input) {
        throw std::runtime_error(
            "Could not open department file: " + filename);
    }

    // Xóa dữ liệu hiện tại trước khi nạp dữ liệu mới.
    itemArr.clear();

    std::string line;

    // Đọc lần lượt từng dòng trong tệp.
    while (std::getline(input, line)) {
        // Bỏ qua dòng rỗng hoặc chỉ chứa khoảng trắng.
        if (trim(line).empty()) continue;

        // Tách dòng thành các trường và loại bỏ khoảng trắng thừa.
        std::vector<std::string> fields = split(line, '|');

        // Mỗi phòng ban cần đúng 4 trường: mã, tên, địa điểm, ngân sách.
        if (fields.size() != 4) {
            throw std::runtime_error(
                "Invalid record format in department file.");
        }

        // Chuyển trường ngân sách từ chuỗi sang số.
        double budget = 0;
        std::stringstream parser(fields[3]);

        // Báo lỗi nếu ngân sách không phải một số hợp lệ.
        if (!(parser >> budget) || !parser.eof()) {
            throw std::runtime_error("Invalid department budget.");
        }

        // Không cho phép mã phòng ban bị trùng.
        if (searchID(fields[0]) != -1) {
            throw std::runtime_error(
                "Duplicate department ID: " + fields[0]);
        }

        // Tạo phòng ban từ dữ liệu vừa đọc và thêm vào danh sách.
        itemArr.emplace_back(fields[0], fields[1], fields[2], budget);
    }

    // Đánh dấu dữ liệu đã được nạp từ tệp và hiện chưa có thay đổi chưa lưu.
    hasLoadFromFile = true;
    hasChangeNotUpdated = false;

    return true;
}
/*
 author:  hoangductuyen
 28/11/2026
 precondition:  lưu dữ liệu phòng ban vào tệp
*/
// Ghi danh sách phòng ban vào tệp có các trường phân cách bằng dấu '|'.
bool DepartmentList::saveToFile(const std::string& filename) {
    // Mở tệp để ghi; nội dung cũ của tệp sẽ bị ghi đè.
    std::ofstream output(filename);

    // Trả về false nếu không mở được tệp.
    if (!output) return false;

    // Ghi thông tin từng phòng ban thành một dòng.
    for (const Department& department : itemArr) {
        output << department.getDepartmentID() << '|'
            << department.getDepartmentName() << '|'
            << department.getLocation() << '|'
            // Ghi ngân sách với 2 chữ số sau dấu thập phân.
            << std::fixed << std::setprecision(2)
            << department.getBudget() << '\n';
    }

    // Đánh dấu dữ liệu đã được lưu, không còn thay đổi chưa cập nhật.
    hasChangeNotUpdated = false;

    return true;
}