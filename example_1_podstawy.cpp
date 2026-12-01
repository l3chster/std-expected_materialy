#include <expected>
#include <iostream>
#include <string>

std::expected<double, std::string> podziel(double a, double b)
{
    if (b == 0)
        return std::unexpected("Nie mozna dzielic przez zero");
    return a / b;
}

int main()
{
    for (double b : {2, 0}) {
        auto wynik = podziel(10, b);

        if (wynik)
            std::cout << "Wynik: " << *wynik << '\n';
        else
            std::cout << "Blad: " << wynik.error() << '\n';
    }
}
