# `std::expected` - wartość albo opis błędu

**C++23 · od podstaw do praktyki**

Funkcja przetwarzająca dane nie zawsze może zwrócić poprawny wynik. Nie można dzielić przez zero, wiek może być ujemny, a login za krótki. `std::expected` pozwala uwzględnić takie sytuacje bezpośrednio w typie zwracanym przez funkcję.

Kod w notatce to fragmenty służące do wyjaśnienia poszczególnych rzeczy. Kompletne programy z nagłówkami i `main()` znajdziesz w podlinkowanych plikach `.cpp`.

## Spis treści

- [`std::expected` - wartość albo opis błędu](#stdexpected---wartość-albo-opis-błędu)
  - [Spis treści](#spis-treści)
  - [1. Po co używać `expected`](#1-po-co-używać-expected)
  - [2. Pierwsza funkcja i odczyt wyniku](#2-pierwsza-funkcja-i-odczyt-wyniku)
  - [3. Wybór typu błędu](#3-wybór-typu-błędu)
  - [4. Sukces bez dodatkowej wartości](#4-sukces-bez-dodatkowej-wartości)
  - [5. Łączenie operacji](#5-łączenie-operacji)
  - [6. Przekazywanie błędu dalej](#6-przekazywanie-błędu-dalej)
  - [7. Pułapki i szczegóły dla dociekliwych](#7-pułapki-i-szczegóły-dla-dociekliwych)
    - [`expected<bool, E>`: stan i odpowiedź to osobne rzeczy](#expectedbool-e-stan-i-odpowiedź-to-osobne-rzeczy)
    - [Domyślny obiekt oznacza sukces](#domyślny-obiekt-oznacza-sukces)
    - [Ten sam typ wartości i błędu jest dozwolony](#ten-sam-typ-wartości-i-błędu-jest-dozwolony)
    - [`expected` może zawierać `unique_ptr`](#expected-może-zawierać-unique_ptr)
    - [Brak stanu pustego nie oznacza braku wyjątków](#brak-stanu-pustego-nie-oznacza-braku-wyjątków)
    - [Koszt zależy od wartości, błędu i sposobu użycia](#koszt-zależy-od-wartości-błędu-i-sposobu-użycia)
    - [Referencja jako wynik wymaga innego opakowania](#referencja-jako-wynik-wymaga-innego-opakowania)
  - [8. Ściągawka](#8-ściągawka)
  - [9. Źródła i dalsza nauka](#9-źródła-i-dalsza-nauka)

## 1. Po co używać `expected`

Załóżmy, że funkcja sprawdza wiek. Dla `20` zwraca `20`, ale dla `-3` musi przekazać informację, że podana wartość jest błędna.
Wartość `-1` jako umowny błąd jest możliwa, lecz nie wyjaśnia przyczyny i wymaga zapamiętania tej umowy. 

```cpp
std::expected<int, BladWieku> sprawdzWiek(int wiek);
```

`int` jest typem poprawnego wyniku, a `BladWieku` - typem informacji o błędzie. Obiekt przechowuje jeden z tych stanów. Dla zwykłego `T` zawiera wartość albo błąd; dla `T = void` reprezentuje sukces bez wartości albo błąd. 

| Sposób zgłaszania niepowodzenia | Kiedy jest użyteczny | Co trzeba uwzględnić |
|---|---|---|
| Umowna wartość, np. `-1` | Prosty, istniejący interfejs | Znaczenie wynika z dokumentacji; mało miejsca na szczegóły |
| `std::optional<T>` | Brak wartości jest normalną odpowiedzią i nie trzeba wyjaśniać przyczyny | Nie zawiera opisu błędu |
| `std::expected<T, E>` | Wywołujący ma rozpoznać i obsłużyć powód niepowodzenia | Po wywołaniu trzeba zdecydować, co zrobić z błędem |
| Wyjątek | Błąd ma przejść przez warstwy kodu do odpowiedniego miejsca obsługi | Trzeba uwzględnić zasady obsługi wyjątków w projekcie |

Dobrym zastosowaniem `expected` jest walidacja danych, parsowanie oraz funkcje fabrykujące obiekty, których utworzenie może się nie udać. Nie ma obowiązku zastępowania nim wszystkich wyjątków. Wybór zależy od interfejsu i sposobu reagowania na błąd.

Uzasadnienie projektu i porównanie dostępnych rozwiązań opisuje [propozycja P0323R12, część „Motivation”](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p0323r12.html).

## 2. Pierwsza funkcja i odczyt wyniku

Pełny program: [example_1_podstawy.cpp](example_1_podstawy.cpp).

```cpp
std::expected<double, std::string> podziel(double a, double b)
{
    if (b == 0)
        return std::unexpected("Nie mozna dzielic przez zero");
    return a / b;
}
```

Do użycia typu potrzebny jest nagłówek `<expected>`. Poprawny wynik zwracamy jako zwykłą wartość.
Błąd opakowujemy w `std::unexpected`, aby jednoznacznie wskazać stan niepowodzenia.

```cpp
auto wynik = podziel(10, 2);
if (wynik) {
    std::cout << *wynik << '\n';
} else {
    std::cout << wynik.error() << '\n';
}
```

`wynik` to zmienna typu `std::expected<double, std::string>`. Przechowuje wartość albo błąd zwrócony przez `podziel`. Użycie `auto` pozwala kompilatorowi ustalić jej typ. Można też zapisać go wprost:

```cpp
std::expected<double, std::string> wynik = podziel(10, 2);
```

Oba zapisy tworzą taką samą zmienną - wybieramy jeden z nich.

`if (wynik)` odpowiada sprawdzeniu `wynik.has_value()`. Dopiero w gałęzi sukcesu używamy `*wynik`.
W gałęzi błędu można bezpiecznie odczytać `error()`.

| Operacja | Znaczenie w C++23 |
|---|---|
| `r.has_value()`, `if (r)` | Sprawdza stan sukcesu |
| `*r`, `r->pole` | Dostęp do wartości; wymaga stanu sukcesu |
| `r.error()` | Dostęp do błędu; wymaga stanu błędu |
| `r.value()` | Zwraca wartość; w stanie błędu rzuca `std::bad_expected_access<E>` |
| `r.value_or(x)` | Zwraca wartość albo zastępcze `x` |
| `r.error_or(e)` | Zwraca błąd albo zastępcze `e`, gdy operacja się udała |

**W C++23 odczyt `*r` w stanie błędu albo `r.error()` w stanie sukcesu oznacza niezdefiniowane zachowanie.**
Nie należy oczekiwać, że taki odczyt zgłosi wyjątek. `value()` ma inne zachowanie, dlatego nie traktujemy tych metod zamiennie.

Dla pierwszego przykładu otrzymasz:

```text
Wynik: 5
Blad: Nie mozna dzielic przez zero
```

`value_or` przydaje się, gdy wartość zastępcza jest świadomą decyzją programu. Na przykład `podziel(3, 0).value_or(-1)` zwróci `-1`, ponieważ dzielenie zakończyło się błędem. Jeśli trzeba pokazać użytkownikowi przyczynę niepowodzenia, najpierw obsłuż błąd zamiast zastępować go np. zerem. Argument `value_or` jest obliczany przed wywołaniem metody: `r.value_or(kosztownaFunkcja())` uruchomi tę funkcję także wtedy, gdy `r` ma poprawną wartość.

## 3. Wybór typu błędu

Pełny program: [example_2_wiek.cpp](example_2_wiek.cpp).

Błąd nie musi być napisem. Jeśli mamy kilka ustalonych powodów niepowodzenia, możemy użyć `enum class`:

```cpp
enum class BladWieku { ujemny, zaDuzy };
```

To dwa nazwane rodzaje błędu. W naszym przykładzie przyjmujemy wiek od 0 do 150:

```cpp
std::expected<int, BladWieku> sprawdzWiek(int wiek)
{
    if (wiek < 0)
        return std::unexpected(BladWieku::ujemny);
    if (wiek > 150)
        return std::unexpected(BladWieku::zaDuzy);
    return wiek;
}
```

Wywołujący najpierw sprawdza stan, a w razie błędu może porównać `wynik.error()` z `BladWieku::ujemny`. Nie musi rozpoznawać błędu po treści zdania. Komunikat dla użytkownika przygotowuje dopiero przy wypisywaniu. Jeśli potrzebujemy tylko prostego opisu, `std::string` też jest dobrym wyborem - tak jak w pierwszym przykładzie.

## 4. Sukces bez dodatkowej wartości

Pełny program: [example_3_void.cpp](example_3_void.cpp).

Walidator nie musi produkować nowego obiektu. Wystarczy odpowiedzieć, czy dane spełniają warunki, a w razie niepowodzenia podać przyczynę:

```cpp
std::expected<void, std::string> sprawdzLogin(const std::string& login);
```

W przykładzie sprawdzamy tylko, czy login ma co najmniej 3 znaki. Sukces zwracamy przez `return {};`, a błąd przez `return std::unexpected(...);`. Po wywołaniu sprawdzamy stan; nie ma wartości do wypisania ani metody `value_or` dla tej specjalizacji.

```cpp
auto wynik = sprawdzLogin("ab");
if (!wynik) {
    std::cout << wynik.error() << '\n';
}
```

`const std::string&` oznacza, że funkcja korzysta z podanego napisu bez kopiowania go i nie zmienia jego treści. Nie jest to wymaganie `expected`, tylko sposób przekazania argumentu.

## 5. Łączenie operacji

Pełny program: [example_4_lancuchy.cpp](example_4_lancuchy.cpp).

Załóżmy, że sprawdzamy punkty z zaliczenia. Najpierw muszą mieścić się w zakresie 0-100, a potem osiągać próg 50 punktów. Dopiero wtedy tworzymy komunikat o zaliczeniu. Każda z dwóch funkcji sprawdzających zwraca `expected<int, string>`.

W pliku `example_4_lancuchy.cpp` używamy `and_then` i `transform`. Poniżej jest **alternatywna wersja tej samej logiki**, zapisana przez zwykłe `if`. Korzysta z funkcji `sprawdzPunkty` i `sprawdzZaliczenie` z tego pliku. Funkcja `opisZaliczenia` jest tu dodana do porównania - nie występuje w samym programie.

```cpp
std::expected<std::string, std::string> opisZaliczenia(int punkty)
{
    auto zakres = sprawdzPunkty(punkty);
    if (!zakres)
        return std::unexpected(zakres.error());

    auto zaliczenie = sprawdzZaliczenie(*zakres);
    if (!zaliczenie)
        return std::unexpected(zaliczenie.error());
    return "Zaliczone, punkty: " + std::to_string(*zaliczenie);
}
```

W `main()` można wtedy użyć `auto wynik = opisZaliczenia(punkty);` zamiast łańcucha trzech operacji. Wyniki będą takie same: komunikat o zaliczeniu albo pierwszy wykryty błąd.

Wersja z programu skraca powyższe sprawdzenia przez operacje nazywane monadycznymi. Do ich stosowania wystarczy rozumieć, w jakim stanie uruchamia się przekazana funkcja i co ma zwrócić.

| Metoda | Kiedy uruchamia funkcję | Co funkcja otrzymuje | Co funkcja zwraca |
|---|---|---|---|
| `and_then(f)` | Sukces | Wartość `T` | `expected<U, E>` z tym samym typem błędu |
| `transform(f)` | Sukces | Wartość `T` | Zwykłe `U`, także `void` |

```cpp
auto wynik = sprawdzPunkty(punkty)
    .and_then(sprawdzZaliczenie)
    .transform([](int p) { return "Zaliczone, punkty: " + std::to_string(p); });
```

Jeśli punkty są poza zakresem, sprawdzanie zaliczenia nie zostanie wywołane. Jeśli punktów jest za mało, nie powstanie komunikat o sukcesie. Błąd zostaje w wyniku i można go wypisać przez `error()`.

Zapis `[](int p) { ... }` to lambda, czyli krótka funkcja wpisana w miejscu użycia. Tutaj dostaje liczbę punktów i zwraca napis. `std::to_string(p)` zamienia liczbę na tekst.

Program wypisuje:

```text
Zaliczone, punkty: 80
Za malo punktow na zaliczenie
Punkty musza byc od 0 do 100
```

W przykładzie wynik ma typ `expected<string, string>`. Nie ma tu niejednoznaczności: zwykły napis oznacza sukces, a `std::unexpected(napis)` oznacza błąd.

Żeby wybrać między `and_then` a `transform`, sprawdź, co zwraca przekazywana funkcja:

- Jeśli zwraca `expected`, użyj `and_then`. W naszym przykładzie `sprawdzZaliczenie` zwraca `expected<int, string>`, czyli punkty albo błąd. `and_then` przyjmuje ten wynik bez dodawania kolejnego opakowania.
- Jeśli zwraca zwykłą wartość, użyj `transform`. Nasza lambda zwraca sam `string` z komunikatem o zaliczeniu. Dopiero `transform` opakowuje ten napis w `expected<string, string>`.

Obie metody zwracają więc `expected`. Różnica dotyczy tego, **co zwraca funkcja przekazana do metody**. Gdybyśmy napisali `.transform(sprawdzZaliczenie)`, wynik tej funkcji zostałby opakowany ponownie: powstałby `expected<expected<int, string>, string>`. Dlatego w tym miejscu używamy `and_then`.

Więcej przykładów znajdziesz w artykule [C++ Stories: std::expected - Monadic Extensions](https://www.cppstories.com/2024/expected-cpp23-monadic/), w częściach o `and_then()` i `transform()`.


## 6. Przekazywanie błędu dalej

Nie każda funkcja musi od razu wypisywać błąd. Można przekazać go do funkcji wywołującej. Na przykład cena biletu zależy od wieku, ale najpierw trzeba sprawdzić, czy wiek ma sens. Korzystamy z `sprawdzWiek` z [przykładu 2](example_2_wiek.cpp):

```cpp
std::expected<int, BladWieku> cenaBiletu(int wiek)
{
    auto wynik = sprawdzWiek(wiek);
    if (!wynik)
        return std::unexpected(wynik.error());

    if (*wynik < 18)
        return 15;
    return 30;
}
```

Dla wieku `16` otrzymujemy cenę `15`, dla `20` cenę `30`, a dla `-3` błąd `BladWieku::ujemny`. To **propagacja błędu**: `cenaBiletu` przekazuje dalej powód niepowodzenia sprawdzania wieku. Dopiero np. w `main()` decydujemy, co wyświetlić. Dzięki temu funkcja licząca cenę nie musi zajmować się komunikacją z użytkownikiem.

## 7. Pułapki i szczegóły dla dociekliwych

To część dodatkowa. Nie trzeba znać poniższych szczegółów, żeby uruchomić cztery podstawowe przykłady.

### `expected<bool, E>`: stan i odpowiedź to osobne rzeczy

```cpp
std::expected<bool, std::string> wynik = false;
// wynik.has_value() == true
// *wynik == false
```

Operacja zakończyła się sukcesem, a uzyskana odpowiedź brzmi `false`. `if (wynik)` sprawdza wyłącznie powodzenie operacji. Po sprawdzeniu stanu można osobno ocenić `*wynik`.

### Domyślny obiekt oznacza sukces

```cpp
std::expected<int, std::string> wynik;
// Stan sukcesu, wartosc int{} == 0.
```

To działa, jeśli `T` można domyślnie skonstruować. `return {};` w funkcji zwracającej taki typ również oznacza sukces. Nie jest sposobem zgłoszenia błędu. Dla `expected<void, E>` domyślna konstrukcja oznacza sukces bez wartości.

### Ten sam typ wartości i błędu jest dozwolony

```cpp
std::expected<int, int> wartosc = 404;
std::expected<int, int> blad = std::unexpected(404);
```

O znaczeniu decyduje sposób konstrukcji, a nie sam typ `int`. Dlatego `unexpected` jest potrzebny także wtedy, gdy w konkretnym programie liczba wygląda jak kod błędu.

### `expected` może zawierać `unique_ptr`

Wartość nie musi być kopiowalna. Funkcja może zwracać `expected<unique_ptr<Obiekt>, Blad>`. Po sprawdzeniu sukcesu da się przejąć obiekt:

```cpp
auto wskaznik = std::move(*wynik);
```

Przenosimy tutaj wewnętrzny `unique_ptr`. Sam `expected` pozostaje w stanie sukcesu, ale jego wskaźnik jest już pusty. Nie należy utożsamiać stanu sukcesu z niezmienioną zawartością po przeniesieniu. Przy łańcuchach operacji na typach niekopiowalnych może być potrzebne `std::move(wynik).and_then(...)`, aby skorzystać z przeciążenia dla obiektu tymczasowego. Zawsze uwzględnij, że oddajesz w ten sposób jego zawartość.

### Brak stanu pustego nie oznacza braku wyjątków

`expected` nie ma odpowiednika `variant::valueless_by_exception`. Zarządza aktywną wartością albo błędem, co wpływa m.in. na ograniczenia operacji zmieniających stan. Na przykład `emplace` dla typu wartości innego niż `void` wymaga konstrukcji, która nie rzuca. Gwarancję i powody tych ograniczeń opisuje [P0323R12, „Never-empty guarantee”](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p0323r12.html).

Nadal mogą rzucać konstruktory `T` i `E`, alokacja napisu lub funkcja przekazana do `transform`. `expected` nie przechwytuje automatycznie tych wyjątków i nie zamienia ich w `E`. Na przykład `make_unique` użyte wewnątrz takiej funkcji nadal może rzucić `std::bad_alloc`. Dlatego zwracanie `expected` nie jest samo w sobie powodem, aby oznaczyć funkcję jako `noexcept`.

### Koszt zależy od wartości, błędu i sposobu użycia

Sam mechanizm przechowywania `expected` nie wymaga osobnej alokacji dynamicznej, ale przechowywany `std::string`, `vector` czy `unique_ptr` może wiązać się z alokacją. Rozmiar obiektu zależy od `T`, `E`, wyrównania i implementacji; nie należy zakładać konkretnej liczby bajtów.

Nie ma też ogólnej reguły, że `expected` będzie szybszy od wyjątków. Liczą się częstotliwość błędów, kopiowanie i przenoszenie danych, optymalizacje oraz docelowa platforma. Wybór interfejsu warto oprzeć na sposobie obsługi błędów, a wymagania wydajnościowe sprawdzić pomiarem.

### Referencja jako wynik wymaga innego opakowania

W C++23 `std::expected<T&, E>` nie jest dozwolony. Jeżeli chcesz zwrócić istniejący obiekt bez kopiowania, możesz rozważyć
`std::expected<std::reference_wrapper<T>, E>` z nagłówka `<functional>`. Takie opakowanie nie przedłuża życia obiektu. To wywołujący musi mieć gwarancję, że referencja pozostanie ważna.

## 8. Ściągawka

| Potrzeba | Zapis |
|---|---|
| Zwróć poprawny wynik | `return wartosc;` |
| Zwróć błąd | `return std::unexpected(blad);` |
| Sukces bez wyniku | `return {};` w `expected<void, E>` |
| Sprawdź sukces | `if (wynik)` lub `wynik.has_value()` |
| Odczytaj wynik po sprawdzeniu | `*wynik` lub `wynik->pole` |
| Odczytaj błąd po sprawdzeniu | `wynik.error()` |
| Zastosuj wartość zastępczą | `wynik.value_or(domyslna)` |
| Wywołaj kolejny krok mogący zawieść | `wynik.and_then(f)` |
| Zmień poprawną wartość | `wynik.transform(f)` |
| Spróbuj obsłużyć błąd | `wynik.or_else(f)` |
| Zmień opis lub typ błędu | `wynik.transform_error(f)` |

Po przeczytaniu spróbuj wyjaśnić własnymi słowami:

- Dlaczego błąd zwraca się przez `unexpected`?
- Kiedy `optional` wystarczy, a kiedy potrzebne jest `expected`?
- Dlaczego nie wolno wywoływać `error()` bez znajomości stanu?
- Czym różnią się `and_then` i `transform`?
- Gdzie powinien powstać komunikat dla użytkownika: w funkcji liczącej cenę czy u wywołującego?


## 9. Źródła i dalsza nauka


| Źródło | Po co do niego zajrzeć |
|---|---|
| [C++ Stories — `std::expected`: Monadic Extensions](https://www.cppstories.com/2024/expected-cpp23-monadic/) | Wyjaśnienia z przykładami; zacznij od części o `and_then` i `transform` |
| [P0323R12 — propozycja `std::expected`](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p0323r12.html) | Motywacja i uzasadnienie projektu; dokument poprzedza ostateczną postać części interfejsu |
| [P2505R5 — operacje monadyczne](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/p2505r5.html) | Historia dodania metod łączących operacje; przy szczegółach używaj też specyfikacji |
| [Szkic standardu: `expected`](https://eel.is/c++draft/expected) | Dokładne wymagania typów i operacji; szkic jest aktualizowany i może wykraczać poza C++23 |
| [GCC / libstdc++ - status C++23](https://gcc.gnu.org/onlinedocs/libstdc++/manual/status.html#status.iso.2023) | Dostępność `expected` i operacji monadycznych w bibliotece GCC |
| [Compiler Explorer](https://godbolt.org/) | Uruchamianie pojedynczych przykładów i oglądanie komunikatów kompilatora |


