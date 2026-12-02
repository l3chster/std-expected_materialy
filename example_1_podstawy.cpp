#include <expected>
#include <iostream>
#include <string>

std::expected<double, std::string> divide(double a, double b)
{
    if (b == 0)
        return std::unexpected("Nie mozna dzielic przez zero");
    return a / b;
}

int main()
{
    for (double b : {2, 0}) {
        auto result = divide(10, b);

        if (result)
            std::cout << "Wynik: " << *result << '\n';
        else
            std::cout << "Blad: " << result.error() << '\n';
    }
}
