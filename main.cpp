#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <map>
#include <sstream>

using namespace std;

class Employee {
private:
    string id;
    string name;
    string department;
    double salary;
    string hireDate;

public:
    Employee() : salary(0.0) {}

    Employee(const string& i, const string& n, const string& d, double s, const string& h)
        : id(i), name(n), department(d), salary(s), hireDate(h) {}

    string getId() const { return id; }
    string getName() const { return name; }
    string getDepartment() const { return department; }
    double getSalary() const { return salary; }
    string getHireDate() const { return hireDate; }

    void setId(const string& i) { id = i; }
    void setName(const string& n) { name = n; }
    void setDepartment(const string& d) { department = d; }
    void setSalary(double s) { salary = s; }
    void setHireDate(const string& h) { hireDate = h; }

    friend ostream& operator<<(ostream& out, const Employee& e) {
        out << e.id << "|" << e.name << "|" << e.department << "|"
           << e.salary << "|" << e.hireDate;
        return out;
    }

    friend istream& operator>>(istream& in, Employee& e) {
        getline(in, e.id, '|');
        getline(in, e.name, '|');
        getline(in, e.department, '|');
        string salStr;
        getline(in, salStr, '|');
        e.salary = stod(salStr);
        getline(in, e.hireDate);
        return in;
    }

    void display() const {
        cout << left << setw(10) << id
             << setw(12) << name
             << setw(12) << department
             << setw(10) << fixed << setprecision(2) << salary
             << setw(12) << hireDate << endl;
    }

    void displayDetail() const {
        cout << "工号: " << id << endl;
        cout << "姓名: " << name << endl;
        cout << "部门: " << department << endl;
        cout << "工资: " << fixed << setprecision(2) << salary << endl;
        cout << "入职日期: " << hireDate << endl;
    }
};

class EmployeeSystem {
private:
    vector<Employee> employees;
    string filename;
    const int PAGE_SIZE = 5;

    bool isValidDate(const string& date) const {
        if (date.length() != 10) return false;
        if (date[4] != '-' || date[7] != '-') return false;
        for (size_t i = 0; i < date.length(); ++i) {
            if (i == 4 || i == 7) continue;
            if (!isdigit(date[i])) return false;
        }
        return true;
    }

    bool confirmAction(const string& message) const {
        char c;
        cout << message << " (y/n): ";
        cin >> c;
        return c == 'y' || c == 'Y';
    }

public:
    EmployeeSystem(const string& fname = "employees.txt") : filename(fname) {
        loadFromFile();
    }

    ~EmployeeSystem() {
        saveToFile();
    }

    void addEmployee() {
        string id, name, dept, hireDate;
        double salary;
        cout << "请输入工号: ";
        cin.ignore();
        getline(cin, id);
        if (id.empty()) {
            cout << "工号不能为空！" << endl;
            return;
        }
        cout << "请输入姓名: ";
        getline(cin, name);
        cout << "请输入部门: ";
        getline(cin, dept);
        cout << "请输入工资: ";
        cin >> salary;
        cin.ignore();
        if (salary < 0) {
            cout << "工资不能为负数！" << endl;
            return;
        }
        cout << "请输入入职日期(YYYY-MM-DD): ";
        getline(cin, hireDate);
        if (!isValidDate(hireDate)) {
            cout << "日期格式无效！" << endl;
            return;
        }

        employees.push_back(Employee(id, name, dept, salary, hireDate));
        cout << "添加成功！" << endl;
    }

    void addSampleData() {
        employees.push_back(Employee("E001", "张三", "技术部", 8000, "2020-01-15"));
        employees.push_back(Employee("E002", "李四", "技术部", 9000, "2019-03-20"));
        employees.push_back(Employee("E003", "王五", "销售部", 7500, "2021-06-10"));
        employees.push_back(Employee("E004", "赵六", "财务部", 7000, "2020-09-01"));
        employees.push_back(Employee("E005", "孙七", "销售部", 8200, "2018-12-25"));
        employees.push_back(Employee("E006", "周八", "人事部", 6800, "2022-02-14"));
        cout << "已添加6条示例数据！" << endl;
    }

    void deleteEmployee() {
        string id;
        cout << "请输入要删除的工号: ";
        cin.ignore();
        getline(cin, id);

        auto it = find_if(employees.begin(), employees.end(),
            [&id](const Employee& e) { return e.getId() == id; });

        if (it != employees.end()) {
            if (confirmAction("确认删除该职工？")) {
                employees.erase(it);
                cout << "删除成功！" << endl;
            }
        } else {
            cout << "未找到该职工！" << endl;
        }
    }

    void modifyEmployee() {
        string id;
        cout << "请输入要修改的工号: ";
        cin.ignore();
        getline(cin, id);

        for (auto& e : employees) {
            if (e.getId() == id) {
                string input;
                double salary;
                cout << "当前信息：" << endl;
                e.displayDetail();
                cout << "请输入新姓名(回车保留): ";
                getline(cin, input);
                if (!input.empty()) e.setName(input);
                cout << "请输入新部门(回车保留): ";
                getline(cin, input);
                if (!input.empty()) e.setDepartment(input);
                cout << "请输入新工资(-1保留): ";
                cin >> salary;
                cin.ignore();
                if (salary != -1) {
                    if (salary >= 0) e.setSalary(salary);
                    else cout << "工资不能为负数，未修改。" << endl;
                }
                cout << "请输入新入职日期(回车保留): ";
                getline(cin, input);
                if (!input.empty()) {
                    if (isValidDate(input)) e.setHireDate(input);
                    else cout << "日期格式无效，未修改。" << endl;
                }
                cout << "修改成功！" << endl;
                return;
            }
        }
        cout << "未找到该职工！" << endl;
    }

    void queryByName() const {
        string name;
        cout << "请输入要查询的姓名: ";
        cin.ignore();
        getline(cin, name);

        bool found = false;
        for (const auto& e : employees) {
            if (e.getName() == name) {
                e.displayDetail();
                found = true;
            }
        }
        if (!found) cout << "未找到该职工！" << endl;
    }

    void queryByDepartment() const {
        string dept;
        cout << "请输入要查询的部门: ";
        cin.ignore();
        getline(cin, dept);

        bool found = false;
        for (const auto& e : employees) {
            if (e.getDepartment() == dept) {
                e.display();
                found = true;
            }
        }
        if (!found) cout << "未找到该部门职工！" << endl;
    }

    void sortByDepartment() {
        sort(employees.begin(), employees.end(),
            [](const Employee& a, const Employee& b) {
                if (a.getDepartment() != b.getDepartment())
                    return a.getDepartment() < b.getDepartment();
                return a.getId() < b.getId();
            });
        cout << "已按部门排序！" << endl;
    }

    void sortBySalary() {
        sort(employees.begin(), employees.end(),
            [](const Employee& a, const Employee& b) {
                return a.getSalary() > b.getSalary();
            });
        cout << "已按工资降序排序！" << endl;
    }

    void sortByHireDate() {
        sort(employees.begin(), employees.end(),
            [](const Employee& a, const Employee& b) {
                return a.getHireDate() < b.getHireDate();
            });
        cout << "已按入职日期排序！" << endl;
    }

    void displayByPage() const {
        if (employees.empty()) {
            cout << "暂无职工信息！" << endl;
            return;
        }

        int totalPages = (employees.size() + PAGE_SIZE - 1) / PAGE_SIZE;
        int currentPage = 1;
        char choice;

        while (true) {
            cout << "\n第 " << currentPage << "/" << totalPages << " 页" << endl;
            cout << left << setw(10) << "工号" << setw(12) << "姓名" << setw(12) << "部门"
                 << setw(10) << "工资" << setw(12) << "入职日期" << endl;
            cout << string(56, '-') << endl;

            int start = (currentPage - 1) * PAGE_SIZE;
            int end = min(start + PAGE_SIZE, (int)employees.size());
            for (int i = start; i < end; ++i) {
                employees[i].display();
            }

            cout << "n. 下一页  p. 上一页  q. 退出分页浏览: ";
            cin >> choice;
            if (choice == 'n' || choice == 'N') {
                if (currentPage < totalPages) currentPage++;
                else cout << "已经是最后一页！" << endl;
            } else if (choice == 'p' || choice == 'P') {
                if (currentPage > 1) currentPage--;
                else cout << "已经是第一页！" << endl;
            } else if (choice == 'q' || choice == 'Q') {
                break;
            }
        }
    }

    void statisticsByDepartment() const {
        map<string, int> deptCount;
        map<string, double> deptSalary;
        for (const auto& e : employees) {
            deptCount[e.getDepartment()]++;
            deptSalary[e.getDepartment()] += e.getSalary();
        }
        cout << "\n部门人数统计：" << endl;
        cout << left << setw(16) << "部门" << setw(8) << "人数" << setw(12) << "平均工资" << endl;
        cout << string(36, '-') << endl;
        for (const auto& pair : deptCount) {
            double avg = deptSalary[pair.first] / pair.second;
            cout << left << setw(16) << pair.first
                 << setw(8) << pair.second
                 << setw(12) << fixed << setprecision(2) << avg << endl;
        }
    }

    void salaryStatistics() const {
        if (employees.empty()) {
            cout << "暂无职工信息！" << endl;
            return;
        }
        double total = 0;
        double maxSalary = employees[0].getSalary();
        double minSalary = employees[0].getSalary();
        for (const auto& e : employees) {
            total += e.getSalary();
            maxSalary = max(maxSalary, e.getSalary());
            minSalary = min(minSalary, e.getSalary());
        }
        cout << "\n工资统计：" << endl;
        cout << "工资总额: " << total << endl;
        cout << "平均工资: " << total / employees.size() << endl;
        cout << "最高工资: " << maxSalary << endl;
        cout << "最低工资: " << minSalary << endl;
    }

    void exportToFile() const {
        string exportName;
        cout << "请输入导出文件名: ";
        cin.ignore();
        getline(cin, exportName);
        ofstream out(exportName);
        if (!out) {
            cout << "导出失败！" << endl;
            return;
        }
        for (const auto& e : employees) {
            out << e << endl;
        }
        out.close();
        cout << "导出成功！" << endl;
    }

    void importFromFile() {
        string importName;
        cout << "请输入导入文件名: ";
        cin.ignore();
        getline(cin, importName);
        ifstream in(importName);
        if (!in) {
            cout << "导入失败！" << endl;
            return;
        }
        int count = 0;
        Employee e;
        while (in >> e) {
            employees.push_back(e);
            count++;
        }
        in.close();
        cout << "导入成功！共导入 " << count << " 条记录。" << endl;
    }

    void backup() const {
        string backupName = filename + ".bak";
        ofstream out(backupName);
        if (!out) {
            cout << "备份失败！" << endl;
            return;
        }
        for (const auto& e : employees) {
            out << e << endl;
        }
        out.close();
        cout << "备份成功！备份文件: " << backupName << endl;
    }

    void displayAll() const {
        if (employees.empty()) {
            cout << "暂无职工信息！" << endl;
            return;
        }
        cout << left << setw(10) << "工号" << setw(12) << "姓名" << setw(12) << "部门"
             << setw(10) << "工资" << setw(12) << "入职日期" << endl;
        cout << string(56, '-') << endl;
        for (const auto& e : employees) {
            e.display();
        }
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out) {
            cout << "保存文件失败！" << endl;
            return;
        }
        for (const auto& e : employees) {
            out << e << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) return;
        employees.clear();
        Employee e;
        while (in >> e) {
            employees.push_back(e);
        }
        in.close();
    }
};

void showMainMenu() {
    cout << "\n======== 公司职工信息管理系统 ========" << endl;
    cout << "1. 职工信息管理" << endl;
    cout << "2. 查询与统计" << endl;
    cout << "0. 退出系统" << endl;
    cout << "======================================" << endl;
    cout << "请选择: ";
}

void showSubMenu1() {
    cout << "\n-------- 职工信息管理 --------" << endl;
    cout << "1. 添加职工" << endl;
    cout << "2. 删除职工" << endl;
    cout << "3. 修改职工" << endl;
    cout << "4. 显示所有职工" << endl;
    cout << "5. 添加示例数据" << endl;
    cout << "0. 返回上级菜单" << endl;
    cout << "------------------------------" << endl;
    cout << "请选择: ";
}

void showSubMenu2() {
    cout << "\n-------- 查询与统计 --------" << endl;
    cout << "1. 按姓名查询" << endl;
    cout << "2. 按部门查询" << endl;
    cout << "3. 按部门排序" << endl;
    cout << "4. 按工资排序" << endl;
    cout << "5. 按入职日期排序" << endl;
    cout << "6. 分页浏览" << endl;
    cout << "7. 统计部门人数" << endl;
    cout << "8. 工资统计" << endl;
    cout << "9. 导出职工信息" << endl;
    cout << "10. 导入职工信息" << endl;
    cout << "11. 备份数据" << endl;
    cout << "0. 返回上级菜单" << endl;
    cout << "----------------------------" << endl;
    cout << "请选择: ";
}

int main() {
    EmployeeSystem system;
    int choice;

    do {
        showMainMenu();
        cin >> choice;

        if (choice == 1) {
            int subChoice;
            do {
                showSubMenu1();
                cin >> subChoice;
                switch (subChoice) {
                    case 1: system.addEmployee(); break;
                    case 2: system.deleteEmployee(); break;
                    case 3: system.modifyEmployee(); break;
                    case 4: system.displayAll(); break;
                    case 5: system.addSampleData(); break;
                    case 0: break;
                    default: cout << "无效选择！" << endl;
                }
            } while (subChoice != 0);
        } else if (choice == 2) {
            int subChoice;
            do {
                showSubMenu2();
                cin >> subChoice;
                switch (subChoice) {
                    case 1: system.queryByName(); break;
                    case 2: system.queryByDepartment(); break;
                    case 3: system.sortByDepartment(); break;
                    case 4: system.sortBySalary(); break;
                    case 5: system.sortByHireDate(); break;
                    case 6: system.displayByPage(); break;
                    case 7: system.statisticsByDepartment(); break;
                    case 8: system.salaryStatistics(); break;
                    case 9: system.exportToFile(); break;
                    case 10: system.importFromFile(); break;
                    case 11: system.backup(); break;
                    case 0: break;
                    default: cout << "无效选择！" << endl;
                }
            } while (subChoice != 0);
        } else if (choice != 0) {
            cout << "无效选择！" << endl;
        }
    } while (choice != 0);

    cout << "感谢使用，再见！" << endl;
    return 0;
}
