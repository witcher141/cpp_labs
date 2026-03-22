#include <cstring>
#include "employees.h"
#include "bin_manip.h"


namespace employee {
    namespace {
        char* copy_c_str(const char* src) {
            if (src == nullptr) {
                char* result = new char[1];
                result[0] = '\0';
                return result;
            }

            std::size_t len = std::strlen(src);
            char* result = new char[len + 1];
            std::memcpy(result, src, len + 1);
            return result;
        }

    }

    Employee::Employee() : _name(copy_c_str("")), _base_salary(0) {}

    Employee::Employee(const char* name, std::int32_t base_salary)
        : _name(copy_c_str(name)), _base_salary(base_salary) {}

    Employee::Employee(const Employee& other)
        : _name(copy_c_str(other._name)), _base_salary(other._base_salary) {}

    Employee& Employee::operator=(const Employee& other) {
        if (this != &other) {
            set_name(other._name);
            _base_salary = other._base_salary;
        }
        return *this;
    }

    Employee::~Employee() {
        delete[] _name;
    }

    void Employee::set_name(const char* name) {
        char* new_name = copy_c_str(name);
        delete[] _name;
        _name = new_name;
    }

    Developer::Developer() : Employee(), _has_bonus(false) {}

    Developer::Developer(const char* name, std::int32_t base_salary, bool has_bonus)
        : Employee(name, base_salary), _has_bonus(has_bonus) {}

    std::int32_t Developer::salary() const {
        return _base_salary + (_has_bonus ? 1000 : 0);
    }

    void Developer::print_text(std::ostream& out) const {
        out << "Developer\n";
        out << "Name: " << _name << '\n';
        out << "Base Salary: " << _base_salary << '\n';
        out << "Has bonus: " << (_has_bonus ? '+' : '-') << '\n';
    }

    void Developer::read_text(std::istream& in) {
        char name[101];
        std::int32_t base_salary = 0;
        std::int32_t has_bonus = 0;

        in >> name >> base_salary >> has_bonus;
        if (!in) {
            return;
        }
        if (has_bonus != 0 && has_bonus != 1) {
            in.setstate(std::ios::failbit);
            return;
        }

        set_name(name);
        _base_salary = base_salary;
        _has_bonus = (has_bonus == 1);
    }

    void Developer::write_binary(std::ostream& out) const {
        out << write_le_int32(1);
        out << write_c_str(_name);
        out << write_le_int32(_base_salary);
        out << write_bool(_has_bonus);
    }

    void Developer::read_binary(std::istream& in) {
        char name[101];
        in >> read_c_str(name, sizeof(name));
        in >> read_le_int32(_base_salary);
        in >> read_bool(_has_bonus);
        if (!in) {
            return;
        }
        set_name(name);
    }

    SalesManager::SalesManager() : Employee(), _sold_nm(0), _price(0) {}

    SalesManager::SalesManager(const char* name, std::int32_t base_salary, std::int32_t sold_nm, std::int32_t price)
        : Employee(name, base_salary), _sold_nm(sold_nm), _price(price) {}

    std::int32_t SalesManager::salary() const {
        return _base_salary + _sold_nm * _price / 100;
    }

    void SalesManager::print_text(std::ostream& out) const {
        out << "Sales Manager\n";
        out << "Name: " << _name << '\n';
        out << "Base Salary: " << _base_salary << '\n';
        out << "Sold items: " << _sold_nm << '\n';
        out << "Item price: " << _price << '\n';
    }

    void SalesManager::read_text(std::istream& in) {
        char name[101];
        std::int32_t base_salary = 0;
        std::int32_t sold_nm = 0;
        std::int32_t price = 0;

        in >> name >> base_salary >> sold_nm >> price;
        if (!in) {
            return;
        }

        set_name(name);
        _base_salary = base_salary;
        _sold_nm = sold_nm;
        _price = price;
    }

    void SalesManager::write_binary(std::ostream& out) const {
        out << write_le_int32(2);
        out << write_c_str(_name);
        out << write_le_int32(_base_salary);
        out << write_le_int32(_sold_nm);
        out << write_le_int32(_price);
    }

    void SalesManager::read_binary(std::istream& in) {
        char name[101];
        in >> read_c_str(name, sizeof(name));
        in >> read_le_int32(_base_salary);
        in >> read_le_int32(_sold_nm);
        in >> read_le_int32(_price);
        if (!in) {
            return;
        }
        set_name(name);
    }

    EmployeeArray::EmployeeArray() = default;

    EmployeeArray::~EmployeeArray() {
        for (Employee* e : _employees) {
            delete e;
        }
    }

    void EmployeeArray::add(Employee* e) {
        _employees.push_back(e);
    }

    std::int32_t EmployeeArray::total_salary() const {
        std::int32_t total = 0;
        for (const Employee* e : _employees) {
            total += e->salary();
        }
        return total;
    }

    std::size_t EmployeeArray::size() const {
        return _employees.size();
    }

    std::ostream& operator<<(std::ostream& out, const Employee& employee) {
        employee.print_text(out);
        return out;
    }

    std::istream& operator>>(std::istream& in, Employee& employee) {
        employee.read_text(in);
        return in;
    }

    std::ofstream& operator<<(std::ofstream& out, const Employee& employee) {
        employee.write_binary(out);
        return out;
    }

    std::ifstream& operator>>(std::ifstream& in, Employee& employee) {
        employee.read_binary(in);
        return in;
    }

    std::ostream& operator<<(std::ostream& out, const EmployeeArray& array) {
        for (std::size_t i = 0; i < array._employees.size(); ++i) {
            out << i + 1 << ". " << *array._employees[i];
        }
        out << "== Total salary: " << array.total_salary() << "\n\n";
        return out;
    }

    std::ofstream& operator<<(std::ofstream& out, const EmployeeArray& array) {
        out << write_le_int32(static_cast<std::int32_t>(array._employees.size()));
        for (const Employee* e : array._employees) {
            out << *e;
        }
        return out;
    }

    std::ifstream& operator>>(std::ifstream& in, EmployeeArray& array) {
        std::int32_t count = 0;
        in >> read_le_int32(count);
        if (!in) {
            return in;
        }

        for (std::int32_t i = 0; i < count; ++i) {
            std::int32_t type = 0;
            in >> read_le_int32(type);
            if (!in) {
                return in;
            }

            Employee* e = nullptr;
            if (type == 1) {
                e = new Developer();
            } else if (type == 2) {
                e = new SalesManager();
            } else {
                in.setstate(std::ios::failbit);
                return in;
            }

            in >> *e;
            if (!in) {
                delete e;
                return in;
            }
            array.add(e);
        }

        return in;
    }
}