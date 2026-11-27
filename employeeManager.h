#pragma once

class DepartmentList;
class EmployeeList;

// ?i?u ph?i các ch?c n?ng menu và vi?c thoát ch??ng trình.
class EmployeeManager {
public:
    // ??c c? hai t?p d? li?u. L?i ? t?p này không ng?n vi?c ??c t?p kia.
    void loadData(DepartmentList& departmentList, EmployeeList& employeeList);

    // Ch?y menu, tr? v? true n?u ng??i dùng yêu c?u l?u khi thoát.
    bool run(DepartmentList& departmentList, EmployeeList& employeeList);

    // Ch? l?u danh sách có thay ??i và thông báo n?u l?u th?t b?i.
    void saveUnsavedChanges(DepartmentList& departmentList, EmployeeList& employeeList);

private:
    // Yêu c?u nh?p mã phòng ban và xóa phòng ban ?ó.
    void handleRemoveDepartment(DepartmentList& departmentList, EmployeeList& employeeList);

    // L?u phòng ban và thông báo k?t qu?.
    void saveDepartmentFile(DepartmentList& departmentList);

    // L?u nhân viên và thông báo k?t qu?.
    void saveEmployeeFile(EmployeeList& employeeList);
};