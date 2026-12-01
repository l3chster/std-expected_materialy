# `std::expected` - materiały do C++23

`std::expected<T, E>` pozwala zwrócić z funkcji wartość albo informację o błędzie. W folderze znajdziesz notatkę wyjaśniającą jego działanie oraz cztery krótkie programy pokazujące kolejne zastosowania.

## Od czego zacząć

1. Przeczytaj [notatkę `materialy_expected.md`](materialy_expected.md). Zawiera wyjaśnienia, fragmenty kodu, pułapki i źródła.
2. Uruchamiaj poniższe przykłady w podanej kolejności. Każdy jest osobnym programem.

| Etap | Program | Czego się nauczysz |
|---|---|---|
| 1. Podstawy | [example_1_podstawy.cpp](example_1_podstawy.cpp) | Sukces, `unexpected`, sprawdzenie stanu |
| 2. Rodzaje błędów | [example_2_wiek.cpp](example_2_wiek.cpp) | Dwa różne błędy zapisane jako `enum class` |
| 3. Walidacja | [example_3_void.cpp](example_3_void.cpp) | `expected<void, E>` - sukces bez dodatkowej wartości |
| 4. Łączenie kroków | [example_4_lancuchy.cpp](example_4_lancuchy.cpp) | `and_then` i `transform` na przykładzie zaliczenia |

Szczegóły dla dociekliwych są w **rozdziale 7 notatki**.

## Kompilacja jednego przykładu

Polecenia wykonaj w folderze `std-expected_materialy`. Potrzebujesz kompilatora obsługującego C++23, np. GCC 13 lub nowszego.

```powershell
g++ -std=c++23 example_1_podstawy.cpp -o example_1.exe
.\example_1.exe
```

Aby uruchomić inny przykład, zmień nazwę pliku w poleceniu. Możesz też wkleić kod do [Compiler Explorer](https://godbolt.org/) i ustawić `-std=c++23`.

## Budowanie całego zestawu

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

Powstaną cztery osobne programy: `example_1`, `example_2`, `example_3` i `example_4`.
Przy MinGW znajdziesz je w `build`, a przy Visual Studio zwykle w `build/Debug` (na Windowsie z rozszerzeniem `.exe`).

Jeśli używasz GCC z MSYS2 w PowerShellu, wybierz generator w pierwszym poleceniu:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

Nie łącz wszystkich plików `.cpp` w jeden program - każdy ma swoje `main()`. Programy wypisują wyniki dla poprawnych i błędnych danych. CMake jest opcjonalny; do nauki wystarczy kompilowanie jednego pliku naraz.



