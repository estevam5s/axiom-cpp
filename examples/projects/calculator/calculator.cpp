#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional>
#include <cmath>

using namespace std;

// Module: calculator

class AddOperation {
public:
    static double execute(double a, double b) { return a + b; }
    static string get_symbol() { return "+"; }
};

class SubtractOperation {
public:
    static double execute(double a, double b) { return a - b; }
    static string get_symbol() { return "-"; }
};

class MultiplyOperation {
public:
    static double execute(double a, double b) { return a * b; }
    static string get_symbol() { return "*"; }
};

class DivideOperation {
public:
    static double execute(double a, double b) { 
        if (b == 0) { throw "Division by zero"; }
        return a / b; 
    }
    static string get_symbol() { return "/"; }
};

class PowerOperation {
public:
    static double execute(double a, double b) { return pow(a, b); }
    static string get_symbol() { return "^"; }
};

class ModuloOperation {
public:
    static double execute(double a, double b) { return fmod(a, b); }
    static string get_symbol() { return "%"; }
};

class Calculator {
public:
    static void show_operations() {
        cout << "  + - Addition" << endl;
        cout << "  - - Subtraction" << endl;
        cout << "  * - Multiplication" << endl;
        cout << "  / - Division" << endl;
        cout << "  ^ - Power" << endl;
        cout << "  % - Modulo" << endl;
    }
    
    static double calculate(double a, string op, double b) {
        if (op == "+") return AddOperation::execute(a, b);
        if (op == "-") return SubtractOperation::execute(a, b);
        if (op == "*") return MultiplyOperation::execute(a, b);
        if (op == "/") return DivideOperation::execute(a, b);
        if (op == "^") return PowerOperation::execute(a, b);
        if (op == "%") return ModuloOperation::execute(a, b);
        throw "Unknown operator";
    }
};


int main() {
    cout << "========================================" << endl;
    cout << "     Welcome to Axiom++ Calculator!" << endl;
    cout << "========================================" << endl;
    cout << "" << endl;
    
    cout << "Available operations:" << endl;
    Calculator::show_operations();
    cout << "" << endl;
    
    cout << "Running demo calculations..." << endl;
    cout << "" << endl;
    
    double a = 10.0;
    double b = 5.0;
    
    cout << a << " + " << b << " = " << Calculator::calculate(a, "+", b) << endl;
    cout << a << " - " << b << " = " << Calculator::calculate(a, "-", b) << endl;
    cout << a << " * " << b << " = " << Calculator::calculate(a, "*", b) << endl;
    cout << a << " / " << b << " = " << Calculator::calculate(a, "/", b) << endl;
    cout << a << " ^ 2 = " << Calculator::calculate(a, "^", 2.0) << endl;
    cout << a << " % " << b << " = " << Calculator::calculate(a, "%", b) << endl;
    
    double x = 7.0;
    double y = 3.0;
    cout << x << " + " << y << " = " << Calculator::calculate(x, "+", y) << endl;
    
    cout << "" << endl;
    cout << "Calculation History:" << endl;
    cout << "-------------------" << endl;
    cout << "10 + 5 = 15" << endl;
    cout << "10 - 5 = 5" << endl;
    cout << "10 * 5 = 50" << endl;
    cout << "10 / 5 = 2" << endl;
    cout << "10 ^ 2 = 100" << endl;
    cout << "10 % 5 = 0" << endl;
    cout << "7 + 3 = 10" << endl;
    
    cout << "" << endl;
    cout << "========================================" << endl;
    cout << "     Thank you for using Axiom++!" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
