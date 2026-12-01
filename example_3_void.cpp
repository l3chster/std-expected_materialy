#include <expected>
#include <iostream>
#include <string>

std::expected<void, std::string> sprawdzLogin(const std::string& login)
{
    if (login.size() < 3)
        return std::unexpected("Login musi miec co najmniej 3 znaki");
    return {}; // Udalo sie, ale nie ma dodatkowej wartosci do zwrocenia.
}

int main()
{
    for (const std::string login : {"ala", "ab"}) {
        auto wynik = sprawdzLogin(login);

        if (wynik)
            std::cout << login << ": poprawny login\n";
        else
            std::cout << login << ": " << wynik.error() << '\n';
    }
}
