#include <expected>
#include <iostream>

enum class BladWieku { ujemny, zaDuzy };

std::expected<int, BladWieku> sprawdzWiek(int wiek)
{
    if (wiek < 0)
        return std::unexpected(BladWieku::ujemny);
    if (wiek > 150)
        return std::unexpected(BladWieku::zaDuzy);
    return wiek;
}

int main()
{
    for (int wiek : {20, -3, 200}) {
        auto wynik = sprawdzWiek(wiek);

        if (wynik)
            std::cout << "Wiek: " << *wynik << '\n';
        else if (wynik.error() == BladWieku::ujemny)
            std::cout << "Wiek nie moze byc ujemny\n";
        else
            std::cout << "Wiek jest za duzy\n";
    }
}
