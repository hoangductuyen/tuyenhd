#pragma once

#include "departmentList.h"
#include "employee.h"
#include "entityList.h"

#include <string>

// Quản lý nhân viên và liên kết của họ với danh sách phòng ban.
class EmployeeList : public EntityList<Employee> {
private:
    DepartmentList& departmentList;

public:
    // Tạo danh sách nhân viên liên kết với danh sách phòng ban được truyền vào.
    explicit EmployeeList(DepartmentList& departmentList);

    // Đọc nhân viên từ tệp (phân cách bằng '|') và tìm phòng ban tương ứng.
    bool loadFromFile(const std::string& filename) override;
    // Ghi tất cả nhân viên, thành công thì xóa cờ chưa lưu.
    bool saveToFile(const std::string& filename) override;
    // Tìm nhân viên theo mã, trả về vị trí hoặc -1.
    int searchID(const std::string& id) override;

    // Nhập thông tin nhân viên và thêm sau khi kiểm tra hợp lệ.
    void addEmployee();
    // Xóa nhân viên sau khi người dùng xác nhận.
    bool removeEmployee();
    // Hiển thị thay đổi của nhân viên và áp dụng sau khi xác nhận.
    bool updateEmployee();
    // In danh sách nhân viên theo thứ tự mã.
    void listEmployees() const;
    // Nhập tên phòng ban và liệt kê nhân viên thuộc phòng ban đó.
    void printBasedDepartmentName();

    // Đếm số nhân viên thuộc phòng ban chỉ định.
    size_t countByDepartment(const std::string& departmentID) const;
    // Chuyển tất cả nhân viên từ phòng ban này sang phòng ban khác.
    void moveDepartment(const std::string& fromID, const Department& target);
    // Xóa tất cả nhân viên thuộc phòng ban chỉ định.
    void removeByDepartment(const std::string& departmentID);
    // Cập nhật thông tin phòng ban trong nhân viên sau khi phòng ban được sửa.
    void synchronizeDepartment(const Department& updatedDepartment);
};