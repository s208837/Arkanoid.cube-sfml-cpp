# Mini gra zręcznościowa (C++ / SFML 3.1)

Projekt zaliczeniowy (Etap I) realizujący prostą grę zręcznościową w języku C++ z wykorzystaniem biblioteki **SFML 3.1** oraz podziałem na moduły obiektowe.

## Opis rozgrywki
* **Sterowanie:** `WASD` lub strzałki (poruszanie kwadratem gracza w granicach okna).
* **Fale kulek (co 10 s):**
  * **0–30 s:** naprzemiennie pojawia się nowa czerwona kulka albo wszystkie aktywne kulki przyspieszają liniowo (z limitem).
  * **30–60 s:** co 10 s pojawia się nowa kulka oraz następuje przyspieszenie liniowe.
  * **Od 60 s:** nowe kulki pojawiają się co 10 s, a przyspieszenie liniowe wszystkich kulek działa osobnym licznikiem co 40 s.
  * **Od 100 s:** co druga nowa kulka ma 2× większy promień i jest 2× wolniejsza.
* **Złoty trójkąt (co 20 s):** po zebraniu przez 10 s aktywna jest moc zjadania kulek (bez końca gry przy trafieniu). W konsoli wypisywane jest odliczanie sekund, a w ostatnich 3 sekundach kwadrat miga między niebieskim a złotym kolorem.
* **Koniec gry:** zderzenie z kulką bez aktywnej mocy zamyka okno gry.

## Struktura projektu
* `main.cpp` — punkt wejścia uruchamiający `SilnikGry`.
* `SilnikGry.hpp`, `SilnikGry.cpp` — pętla gry, timery, kolizje, cykl życia obiektów i renderowanie.
* `Gracz.hpp`, `Gracz.cpp` — obsługa gracza, granic ekranu i efektu migania.
* `Kulka.hpp`, `Kulka.cpp` — ruch, odbijanie od ścian i liniowe przyspieszanie kulek.
* `ZlotyTrojkat.hpp`, `ZlotyTrojkat.cpp` — power-up pojawiający się na planszy.
* `LogikaFali.hpp`, `LogikaFali.cpp` — czysta logika progów fal i przyspieszenia (testowalna bez SFML).
* `test_logiki.cpp` — testy jednostkowe/automatyczne logiki fal bez zależności od SFML.
* `run.bat` — skrypt kompilujący i uruchamiający grę (MinGW + SFML 3.1.0).

## Jak uruchomić grę
1. Zainstaluj **SFML 3.1.0** oraz kompilator **MinGW (`g++`)** obsługujący C++17.
2. Upewnij się, że pliki DLL z `SFML-3.1.0\bin` są dostępne dla pliku wykonywalnego (np. skopiowane obok `.exe` lub w `PATH`).
3. Otwórz `run.bat` i dopasuj ścieżki do swoich katalogów:
   * `GXX` (ścieżka do `g++.exe`),
   * `INC` (ścieżka do `SFML-3.1.0\include`),
   * `LIB` (ścieżka do `SFML-3.1.0\lib`).
4. Uruchom `run.bat` dwuklikiem lub z konsoli `cmd`.

## Jak uruchomić testy logiki (bez SFML)
W konsoli `cmd` w folderze projektu:

```bat
g++ -std=c++17 -Wall -Wextra test_logiki.cpp LogikaFali.cpp -o test_logiki.exe
test_logiki.exe