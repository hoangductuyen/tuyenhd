#pragma once

#include "department.h"

#include <string>

// Lưu mã, phòng ban, họ tên, chức vụ và lương của nhân viên.
class Employee {
private:
    std::string employeeID;
    Department department;
    std::string fullName;
    std::string position;
    double salary;

public:
    // Tạo nhân viên rỗng với lương bằng 0.
    Employee();
    // Tạo nhân viên với các giá trị được truyền vào.
    Employee(std::string employeeID, Department department,
        std::string fullName, std::string position, double salary);

    // Trả về mã nhân viên.
    std::string getEmployeeID() const;
    // Trả về phòng ban của nhân viên.
    Department getDepartment() const;
    // Trả về họ tên của nhân viên.
    std::string getFullName() const;
    // Trả về chức vụ của nhân viên.
    std::string getPosition() const;
    // Trả về lương của nhân viên.
    double getSalary() const;

    // Thay đổi mã nhân viên.
    void setEmployeeID(const std::string& value);
    // Thay đổi phòng ban của nhân viên.
    void setDepartment(const Department& value);
    // Thay đổi họ tên của nhân viên.
    void setFullName(const std::string& value);
    // Thay đổi chức vụ của nhân viên.
    void setPosition(const std::string& value);
    // Thay đổi lương của nhân viên.
    void setSalary(double value);

    // Định dạng thông tin nhân viên và phòng ban thành một dòng dễ đọc.
    std::string toString() const;
    // So sánh để sắp xếp nhân viên theo mã.
    bool operator<(const Employee& other) const;
};