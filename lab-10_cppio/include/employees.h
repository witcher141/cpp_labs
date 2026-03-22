#ifndef LAB10_EMPLOYEES_H_INCLUDED
#define LAB10_EMPLOYEES_H_INCLUDED

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <istream>
#include <ostream>
#include <vector>

namespace employee {

    class Employee {
    public:
        Employee();
        Employee(const char* name, std::int32_t base_salary);
        Employee(const Employee& other);
        Employee& operator=(const Employee& other);
        virtual ~Employee();

        virtual std::int32_t salary() const = 0;

        friend std::ostream& operator<<(std::ostream& out, const Employee& employee);
        friend std::istream& operator>>(std::istream& in, Employee& employee);
        friend std::ofstream& operator<<(std::ofstream& out, const Employee& employee);
        friend std::ifstream& operator>>(std::ifstream& in, Employee& employee);

    protected:
        char* _name;
        std::int32_t _base_salary;

        void set_name(const char* name);

        virtual void print_text(std::ostream& out) const = 0;
        virtual void read_text(std::istream& in) = 0;
        virtual void write_binary(std::ostream& out) const = 0;
        virtual void read_binary(std::istream& in) = 0;
    };

    class Developer : public Employee {
    public:
        Developer();
        Developer(const char* name, std::int32_t base_salary, bool has_bonus);

        std::int32_t salary() const override;

    protected:
        void print_text(std::ostream& out) const override;
        void read_text(std::istream& in) override;
        void write_binary(std::ostream& out) const override;
        void read_binary(std::istream& in) override;

    private:
        bool _has_bonus;
    };

    class SalesManager : public Employee {
    public:
        SalesManager();
        SalesManager(const char* name, std::int32_t base_salary, std::int32_t sold_nm, std::int32_t price);

        std::int32_t salary() const override;

    protected:
        void print_text(std::ostream& out) const override;
        void read_text(std::istream& in) override;
        void write_binary(std::ostream& out) const override;
        void read_binary(std::istream& in) override;

    private:
        std::int32_t _sold_nm;
        std::int32_t _price;
    };

    class EmployeeArray {
    public:
        EmployeeArray();
        ~EmployeeArray();

        EmployeeArray(const EmployeeArray&) = delete;
        EmployeeArray& operator=(const EmployeeArray&) = delete;

        void add(Employee* e);
        std::int32_t total_salary() const;
        std::size_t size() const;

        friend std::ostream& operator<<(std::ostream& out, const EmployeeArray& array);
        friend std::ofstream& operator<<(std::ofstream& out, const EmployeeArray& array);
        friend std::ifstream& operator>>(std::ifstream& in, EmployeeArray& array);

    private:
        std::vector<Employee*> _employees;
    };

    std::ostream& operator<<(std::ostream& out, const Employee& employee);
    std::istream& operator>>(std::istream& in, Employee& employee);
    std::ofstream& operator<<(std::ofstream& out, const Employee& employee);
    std::ifstream& operator>>(std::ifstream& in, Employee& employee);

    std::ostream& operator<<(std::ostream& out, const EmployeeArray& array);
    std::ofstream& operator<<(std::ofstream& out, const EmployeeArray& array);
    std::ifstream& operator>>(std::ifstream& in, EmployeeArray& array);
}

#endif