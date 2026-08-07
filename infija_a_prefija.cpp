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

string postfijaPrefija(string postfija) {
    stack<string> pila;

    for (int i = 0; i < postfija.length(); i++) {
        char caracter = postfija[i];

        if (isalnum(caracter)) {
            string elemento = "";
            elemento += caracter;
            pila.push(elemento);
        }
        else {
            string operando2 = pila.top();
            pila.pop();

            string operando1 = pila.top();
            pila.pop();

            string nueva = "";
            nueva += caracter;
            nueva += operando1;
            nueva += operando2;

            pila.push(nueva);
        }
    }

    return pila.top();
}

int main() {
    string expresion;

    cout << "Ingrese una expresion infija: ";
    cin >> expresion;

    string postfija = infijaPostfija(expresion);
    string prefija = postfijaPrefija(postfija);

    cout << "Postfija: " << postfija << endl;
    cout << "Prefija: " << prefija << endl;

    return 0;
}
