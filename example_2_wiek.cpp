#include <expected>
#include <iostream>

enum class BladWieku { ujemny, zaDuzy };

std::expected<int, BladWieku> validateAge(int age)
{
    if (age < 0)
        return std::unexpected(BladWieku::ujemny);
    if (age > 150)
        return std::unexpected(BladWieku::zaDuzy);
    return age;
}

int main()
{
    for (int age : {20, -3, 200}) {
        auto result = validateAge(age);

        if (result)
            std::cout << "Wiek: " << *result << '\n';
        else if (result.error() == BladWieku::ujemny)
            std::cout << "Wiek nie moze byc ujemny\n";
        else
            std::cout << "Wiek jest za duzy\n";
    }
}
