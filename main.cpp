#define _USE_MATH_DEFINES
#include <iostream>
#include <fstream>
#include <cmath>
#include <sstream>
#include <string>
#include <stdexcept>
#include <windows.h>

using namespace std;

double vvestyDodatneChyslo(const char* povidomlennia) {
    double x;
    string ryadok;

    while (true) {
        cout << povidomlennia;
        getline(cin, ryadok);

        stringstream potik(ryadok);
        char sim;

        if (potik >> x &&
            !(potik >> sim) &&
            isfinite(x) && x > 0) {
            return x;
        }

        cout << "Помилка! Введiть правильне додатне число."
            << endl;
    }
}

class Sfera {
protected:
    double r;

public:
    Sfera(double radius) {
        r = radius;
    }

    double obiemSfery() {
        return (4.0 / 3.0) * M_PI * r * r * r;
    }

    double ploshchaPoverkhniSfery() {
        return 4.0 * M_PI * r * r;
    }

    void vyvidSfery(ostream& out) {
        out << "Сфера:" << endl;
        out << "Радiус: " << r << endl;
        out << "Об'єм: " << obiemSfery() << endl;
        out << "Площа поверхнi: " << ploshchaPoverkhniSfery() << endl;
    }
};

class Kub {
protected:
    double a;

public:
    Kub(double storona) {
        a = storona;
    }

    double obiemKuba() {
        return a * a * a;
    }

    double ploshchaPoverkhniKuba() {
        return 6.0 * a * a;
    }

    double radiusVpysanoiSfery() {
        return a / 2.0;
    }

    void vyvidKuba(ostream& out) {
        out << "Куб:" << endl;
        out << "Довжина ребра: " << a << endl;
        out << "Об'єм: " << obiemKuba() << endl;
        out << "Площа поверхнi: " << ploshchaPoverkhniKuba() << endl;
    }
};

class SferaVKubi : public Sfera, public Kub {
public:
    SferaVKubi(double radius, double storona)
        : Sfera(radius), Kub(storona) {

        double rVpisane = radiusVpysanoiSfery();

        if (abs(r - rVpisane) > 0.00001) {
            throw invalid_argument(
                "Сфера не вписана у куб! Радiус сфери не дорiвнює "
                "половинi ребра куба."
            );
        }
    }

    void vyvidInformatsii(ostream& out) {
        out << "Сфера, вписана у куб" << endl;
        out << "------------------------" << endl;

        vyvidSfery(out);

        out << "------------------------" << endl;

        vyvidKuba(out);

        out << "------------------------" << endl;
        out << "Сфера вписана у куб." << endl;
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    double r, a;

    r = vvestyDodatneChyslo("Введiть радiус сфери: ");

    a = vvestyDodatneChyslo("Введiть довжину ребра куба: ");

    try {
        SferaVKubi figura(r, a);

        cout << endl;
        figura.vyvidInformatsii(cout);

        ofstream file("figury.txt");

        if (!file.is_open()) {
            cout << "Не вдалося вiдкрити файл." << endl;
            return 1;
        }

        figura.vyvidInformatsii(file);
        file.close();

        cout << endl;
        cout << "Iнформацiю записано у файл figury.txt" << endl;
    }
    catch (const invalid_argument& e) {
        cout << endl;
        cout << "Помилка: " << e.what() << endl;
        return 1;
    }

    return 0;
}