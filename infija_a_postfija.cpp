#include <iostream>
#include <stack>
#include <string>
#include <cctype>

using namespace std;

int prioridad(char op) {
    if (op == '$')
        return 3;

    if (op == '*' || op == '/')
        return 2;

    if (op == '+' || op == '-')
        return 1;

    return 0;
}

string infijaPostfija(string expresion) {
    stack<char> pila;
    string resultado = "";

    for (int i = 0; i < expresion.length(); i++) {
        char caracter = expresion[i];

        if (isalnum(caracter)) {
            resultado += caracter;
        }
        else if (caracter == '(') {
            pila.push(caracter);
        }
        else if (caracter == ')') {
            while (!pila.empty() && pila.top() != '(') {
                resultado += pila.top();
                pila.pop();
            }

            if (!pila.empty())
                pila.pop();
        }
        else {
            while (!pila.empty() &&
                   pila.top() != '(' &&
                   prioridad(pila.top()) >= prioridad(caracter)) {
                resultado += pila.top();
                pila.pop();
            }

            pila.push(caracter);
        }
    }

    while (!pila.empty()) {
        resultado += pila.top();
        pila.pop();
    }

    return resultado;
}

int main() {
    string expresion;

    cout << "Ingrese una expresion infija: ";
    cin >> expresion;

    cout << "Postfija: " << infijaPostfija(expresion) << endl;

    return 0;
}
