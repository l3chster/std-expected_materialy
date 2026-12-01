#include <expected>
#include <iostream>
#include <string>

std::expected<int, std::string> sprawdzPunkty(int punkty)
{
    if (punkty < 0 || punkty > 100)
        return std::unexpected("Punkty musza byc od 0 do 100");
    return punkty;
}

std::expected<int, std::string> sprawdzZaliczenie(int punkty)
{
    if (punkty < 50)
        return std::unexpected("Za malo punktow na zaliczenie");
    return punkty;
}

int main()
{
    for (int punkty : {80, 30, 120}) {
        auto wynik = sprawdzPunkty(punkty)
            .and_then(sprawdzZaliczenie)
            .transform([](int p) { return "Zaliczone, punkty: " + std::to_string(p); });

        if (wynik)
            std::cout << *wynik << '\n';
        else
            std::cout << wynik.error() << '\n';
    }
}
