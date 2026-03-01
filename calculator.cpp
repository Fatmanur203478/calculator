#include <iostream>

int main() {
    double num1, num2;
    double result;
    char Operation;
    double memory = 0;   // Memory similation (RAM)
    int Choice;

    std::cout << "Mini Calculator with Memory Simulation \n ";
    do {
        std::cout << "\nChoose an Option:\n";
        std::cout << "1. New calculation\n";
        std::cout << "2. Show memory\n";
        std::cout << "3. Clear memory \n";
        std::cout << "Choice:";
        std::cin >> Choice;

        if (Choice == 1) {
            std::cout << "Enter first number :";
            std::cin >> num1;

            std::cout << "Enter operation (+ - * /)";
            std::cin >> Operation;

            std::cout << "Enter second number:";
            std::cin >> num2;

            if (Operation == '+')
                memory = num1 + num2;
            else if (Operation == '-')
                memory = num1 - num2;
            else if (Operation == '*')
                memory = num1 * num2;
            else if (Operation == '/') {
                if (num2 == 0) {
                    std::cout << "Error: Division by zero!\n";
                    continue;
                }
                else
                    memory = num1 / num2;
            }
            else {
                std::cout << "Invalid Operation!\n";
                continue;
            }
            std::cout << "Result stored in memory:" << memory << '\n';


        }
        else if (Choice == 2) {
            std::cout << "Current memory value:" << memory << '\n';
        }
        else if (Choice == 3) {
            memory = 0;
            std::cout << "Memory cleared.\n";
        }
        else if (Choice == 4) {
            std::cout << "Program exited.\n";
        }
        else {
            std::cout << "Invalid Choice!\n";
        }

    } while (Choice != 4);

    return 0;
}