#include <array>
#include <iostream>
#include <string>
#include <utility>
#include "matrix.h"

namespace {

int parse_register(const std::string& token) {
    return token[1] - '0';
}

}

int main() {
    std::array<my_matrix::Matrix, 10> registers;
    std::string command;

    while (std::cin >> command) {
        try {
            if (command == "exit") {
                break;
            }

            if (command == "load") {
                std::string reg_token;
                std::string filename;
                std::cin >> reg_token >> filename;

                const int reg = parse_register(reg_token);
                my_matrix::Matrix loaded = my_matrix::Matrix::load_from_file(filename);
                registers[reg] = std::move(loaded);
            } else if (command == "print") {
                std::string reg_token;
                std::cin >> reg_token;

                const int reg = parse_register(reg_token);
                std::cout << registers[reg];
            } else if (command == "add") {
                std::string reg1_token;
                std::string reg2_token;
                std::cin >> reg1_token >> reg2_token;

                const int reg1 = parse_register(reg1_token);
                const int reg2 = parse_register(reg2_token);

                my_matrix::Matrix result = registers[reg1] + registers[reg2];
                registers[reg1] = std::move(result);
            } else if (command == "mul") {
                std::string reg1_token;
                std::string reg2_token;
                std::cin >> reg1_token >> reg2_token;

                const int reg1 = parse_register(reg1_token);
                const int reg2 = parse_register(reg2_token);

                my_matrix::Matrix result = registers[reg1] * registers[reg2];
                registers[reg1] = std::move(result);
            } else if (command == "elem") {
                std::string reg_token;
                long long row = 0;
                long long col = 0;
                std::cin >> reg_token >> row >> col;

                const int reg = parse_register(reg_token);
                std::cout << registers[reg].elem(row, col) << '\n';
            } else {
                return 0;
            }
        } catch (const my_matrix::MatrixException& e) {
            std::cout << e.what() << '\n';
        } catch (const std::bad_alloc&) {
            std::cout << "Unable to allocate memory." << '\n';
        }
    }

    return 0;
}