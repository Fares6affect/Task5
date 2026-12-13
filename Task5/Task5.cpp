#include <iostream>
#include <cmath>
#include <iomanip>
#include <windows.h>

using namespace std;

double f1(double x) { return sin(x); }
double f2(double x) { return x * x; }
double f3(double x) { return exp(-x * x); }

double (*pf)(double) = f1;

double f(double x) {
    return pf(x);
}

// Формула Симпсона
double simpson(double a, double b, int n) {
    double h = (b - a) / n;
    double sum = f(a) + f(b);
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        sum += (i % 2 == 0 ? 2.0 : 4.0) * f(x);
    }
    return sum * h / 3.0;
}

// Интегрирование с автоподбором шага (Рунге)
double integrate(double a, double b, double eps) {
    int n = 2;
    double I_prev = simpson(a, b, n);

    const int maxIter = 30;
    for (int k = 0; k < maxIter; ++k) {
        n *= 2;
        double I_curr = simpson(a, b, n);

        double err = fabs(I_curr - I_prev) / 15.0;

        cout << "n = " << setw(8) << n
            << "   I = " << setprecision(12) << I_curr
            << "   err = " << err << "\n";

        if (err < eps)
            return I_curr;

        I_prev = I_curr;
    }
    cerr << "Точность не достигнута за " << maxIter << " итераций\n";
    return I_prev;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "Russian");

    const double PI = acos(-1.0);

    // Меню выбора функции 
    cout << "Выберите подынтегральную функцию:\n";
    cout << "  1) sin(x)        на [0, pi]\n";
    cout << "  2) x^2           на [0, 1]\n";
    cout << "  3) exp(-x^2)     на [0, 1]\n";
    cout << "Ваш выбор: ";

    int choice;
    cin >> choice;

    double a, b, exact;
    switch (choice) {
    case 1: pf = f1; a = 0.0; b = PI; exact = 2.0;               break;
    case 2: pf = f2; a = 0.0; b = 1.0; exact = 1.0 / 3.0;        break;
    case 3: pf = f3; a = 0.0; b = 1.0; exact = 0.7468241328124;  break;
    default:
        cerr << "Неверный выбор!\n";
        return 1;
    }

    double eps;
    cout << "\nВведите точность eps (например, 1e-6): ";
    cin >> eps;

    if (eps <= 0.0) {
        cerr << "Точность должна быть положительной!\n";
        return 1;
    }

    cout << "\nИнтеграл на [" << a << ", " << b << "], eps = " << eps << "\n\n";
    double result = integrate(a, b, eps);

    cout << "\nРезультат:       " << setprecision(15) << result << "\n";
    cout << "Точное значение: " << exact << "\n";
    cout << "Ошибка:          " << fabs(result - exact) << "\n";
    return 0;
}