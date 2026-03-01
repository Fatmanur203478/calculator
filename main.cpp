#include <iostream>

/*--------Inline function--------*/
template<typename T>
inline void printResult(T result) {
    std::cout << "Result: " << result << '\n';
}

class Calculator {
private:
    Calculator() {};
public:
    static std::string getMenu() {
        return
            "===MENU===\n\
1) New calculation\n\
2) Show memory\n\
3) Clear memory\n\
4) Use memory value in calculation\n\
5) Exit\n\
Choice: ";
    };

    template<typename T>
    static T add(T a, T b) {
        static_assert(std::is_arithmetic_v<T>,
            "Non arithmetic type declared for function 'add'");
        return a + b;
    }

    template<typename T>
    static T subtract(T a, T b) {
        static_assert(std::is_arithmetic_v<T>,
            "Non arithmetic type declared for function 'subtract'");
        return a - b;
    }

    template<typename T>
    static T multiply(T a, T b) {
        static_assert(std::is_arithmetic_v<T>,
            "Non arithmetic type declared for function 'multiply'");
        return a * b;
    }

    // Do not check for div by 0 error. The task of this function is just to perform the division
    template<typename T>
    static T divide(T a, T b) {
        static_assert(std::is_arithmetic_v<T>,
            "Non arithmetic type declared for function 'divide'");
        return a / b;
    }

    enum class Operator {
        UDef,
        Add,
        Sub,
        Mul,
        Div
    };

    /*------Operation selection (char)-------*/
    static Operator selectOperation(char op) {
        switch (op) {
        case '+': return Operator::Add;
        case '-': return Operator::Sub;
        case '*': return Operator::Mul;
        case '/': return Operator::Div;
        default: return Operator::UDef;
        }
    }

    template<typename T>
    static T performOperation(T left, T right, Operator op) {
        switch (op) {
        case Operator::Add: return add(left, right);
        case Operator::Sub: return subtract(left, right);
        case Operator::Mul: return multiply(left, right);
        case Operator::Div: return divide(left, right);
        case Operator::UDef: return 0;
        }
    }
};

template<typename T>
T getNumericInput() {
    static_assert(std::is_arithmetic_v<T>,
        "Non arithmetic type declared for function 'getNumericInput'");

    T value = 0;
    std::cin >> value;
    return value;
}

const char getCharInput() {
    std::string input;
    std::cin >> input;
    return input[0];
}

int main() {
    double num1 = 0, num2 = 0;
    char OpChar = 0;
    Calculator::Operator op = Calculator::Operator::UDef;
    //RAM simulation: memory variable
    double memory = 0;

    bool running = true;

    int choice;
    std::cout << "Mini Calculator + Memory Simulation\n";
    do {
        std::cout << Calculator::getMenu();
        std::cin >> choice;

        if (choice == 1) {
            std::cout << "Enter first number: ";
            num1 = getNumericInput<double>();
            std::cout << "Choose Operation (+ - * /): ";
            OpChar = getCharInput();
            std::cout << "Enter second number: ";
            num2 = getNumericInput<double>();

            // Select operation using enum
            op = Calculator::selectOperation(OpChar);

            if (op == Calculator::Operator::UDef) {
                std::cout << "Invalid Operation!\n";
                continue;
            }

            double result = Calculator::performOperation(num1, num2, op);

            printResult(result);

            //ask user whether to store result in memory
            std::cout << "Store result in memory? (y/n): ";
            char save = getCharInput();
            if (save == 'y' || save == 'Y') {
                memory = result;
                std::cout << "Result stored in memory (RAM simulation).\n";
            }

        }
        else if (choice == 2) {
            std::cout << "Memory: " << memory << '\n';

        }
        else if (choice == 3) {
            memory = 0;
            std::cout << "Memory cleared.\n";

        }
        else if (choice == 4) {
            std::cout << "Memory value:" << memory << '\n';
            std::cout << "Choose Operation(+ - * /):";
            OpChar = getCharInput();

            std::cout << "Enter another number:";
            num2 = getNumericInput<double>();

            op = Calculator::selectOperation(OpChar);

            if (op == Calculator::Operator::UDef) {
                std::cout << "Invalid Operation!\n";
                continue;
            }

            double result = Calculator::performOperation(num1, num2, op);

            printResult(result);
            char update;
            std::cout << "Update memory with this result? (y/n):";
            std::cin >> update;
            if (update == 'y' || update == 'Y') {
                memory = result;
                std::cout << "Memory updated.\n";
            }

        }
        else if (choice == 5) {
            std::cout << "Exiting program...\n";
            running = false;

        }
        else {
            std::cout << "\nInvalid Choice!\n";
            choice = 0;
        }

        std::cout << std::endl;

    } while (running);
    //small tech demo(overloading+ default parameter)
    std::cout << "\n---Mini Technical Demo----\n";
    std::cout << "Overloading (int): add(2,3)=" << Calculator::add(2, 3) << '\n';
    std::cout << "Default parameter: divide(10)=" << Calculator::divide(10, 1) << "(10/1)\n";

    return 0;
}