#include <expected>
#include <iostream>
#include <string>

std::expected<int, std::string> validatePoints(int points)
{
    if (points < 0 || points > 100)
        return std::unexpected("Punkty musza byc od 0 do 100");
    return points;
}

std::expected<int, std::string> validatePassingScore(int points)
{
    if (points < 50)
        return std::unexpected("Za malo punktow na zaliczenie");
    return points;
}

int main()
{
    for (int points : {80, 30, 120}) {
        auto result = validatePoints(points)
            .and_then(validatePassingScore)
            .transform([](int p) { return "Zaliczone, punkty: " + std::to_string(p); });

        if (result)
            std::cout << *result << '\n';
        else
            std::cout << result.error() << '\n';
    }
}
