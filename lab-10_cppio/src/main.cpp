#include <fstream>
#include <iostream>
#include <string>
#include "employees.h"

namespace {

    employee::Employee* create_employee_by_type(std::int32_t type) {
        if (type == employee::Developer::TYPE) {
            return new employee::Developer();
        }
        if (type == employee::SalesManager::TYPE) {
            return new employee::SalesManager();
        }
        return nullptr;
    }

    void do_add(employee::EmployeeArray& employees) {
        std::int32_t type = 0;
        std::cin >> type;

        employee::Employee* employee = create_employee_by_type(type);
        if (employee == nullptr) {
            std::cin.setstate(std::ios::failbit);
            return;
        }

        std::cin >> *employee;
        if (!std::cin) {
            delete employee;
            return;
        }

        employees.add(employee);
    }

    void do_list(const employee::EmployeeArray& employees) {
        std::cout << employees;
    }

    void do_save(const employee::EmployeeArray& employees) {
        std::string file_name;
        std::cin >> file_name;

        std::ofstream out(file_name.c_str(), std::ios::binary);
        if (!out) {
            return;
        }

        out << employees;
    }

    void do_load(employee::EmployeeArray& employees) {
        std::string file_name;
        std::cin >> file_name;

        std::ifstream in(file_name.c_str(), std::ios::binary);
        if (!in) {
            return;
        }

        in >> employees;
    }

    }

    int main() {
        employee::EmployeeArray employees;
        std::string command;

        while (std::cin >> command) {
            if (command == "exit") {
                break;
            } else if (command == "add") {
                do_add(employees);
            } else if (command == "list") {
                do_list(employees);
            } else if (command == "save") {
                do_save(employees);
            } else if (command == "load") {
                do_load(employees);
            }
        }

      return 0;
}