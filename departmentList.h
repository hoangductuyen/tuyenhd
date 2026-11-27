#pragma once

#include "department.h"
#include "entityList.h"

#include <string>
#include <vector>

class EmployeeList;

// Quản lý phòng ban và đồng bộ thay đổi phòng ban với nhân viên.
class DepartmentList : public EntityList<Department> {
private:
    std::vector<Department>& departments();
    const std::vector<Department>& departments() const;

public:
    // Tạo danh sách phòng ban rỗng.
    DepartmentList();

    // Đọc phòng ban từ tệp (phân cách bằng '|'), từ chối dòng sai định dạng hoặc trùng mã.
    bool loadFromFile(const std::string& filename) override;
    // Ghi tất cả phòng ban vào tệp, thành công thì xóa cờ chưa lưu.
    bool saveToFile(const std::string& filename) override;
    // Tìm phòng ban theo mã, trả về vị trí hoặc -1.
    int searchID(const std::string& id) override;

    // Trả về phòng ban tại vị trí chỉ định, hoặc phòng ban rỗng nếu vị trí không hợp lệ.
    Department getDepartment(int index) const;
    // Hiển thị phòng ban và yêu cầu nhập mã phòng ban hợp lệ.
    Department getUserChoice();
    // Trả về bản sao của tất cả phòng ban.
    std::vector<Department> getDepartments() const;
    // Nhập và thêm phòng ban có mã không trùng.
    void addDepartment();
    // Hiển thị thay đổi và cập nhật phòng ban sau khi xác nhận.
    void updateDepartment(EmployeeList& employeeList);
    // Xóa phòng ban sau khi xử lý các nhân viên thuộc phòng ban đó.
    bool removeDepartment(const std::string& id, EmployeeList& employeeList);
    // In tất cả phòng ban, hoặc thông báo nếu danh sách rỗng.
    void listDepartments() const;
};