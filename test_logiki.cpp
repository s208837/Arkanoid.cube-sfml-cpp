#include "LogikaFali.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    StanFali stan;

    // 10s: pierwsza nowa kulka
    DecyzjaFali f1 = obliczFaleCo10s(10.f, stan);
    assert(f1.dodajKulke && !f1.przyspieszWszystkie);

    // 20s: przyspieszenie liniowe
    DecyzjaFali f2 = obliczFaleCo10s(20.f, stan);
    assert(!f2.dodajKulke && f2.przyspieszWszystkie);
    assert(std::fabs(stan.dodatekPredkosci - 25.f) < 1e-4f);

    // 30s: nowa kulka + przyspieszenie
    DecyzjaFali f3 = obliczFaleCo10s(30.f, stan);
    assert(f3.dodajKulke && f3.przyspieszWszystkie);

    // 60s: tylko nowa kulka (przyspieszenie przeniesione do osobnego licznika 40s)
    DecyzjaFali f6 = obliczFaleCo10s(60.f, stan);
    assert(f6.dodajKulke && !f6.przyspieszWszystkie);

    // 100s: co druga kulka duża (32) i 2x wolniejsza (0.5)
    DecyzjaFali f10 = obliczFaleCo10s(100.f, stan);
    assert(f10.duzaKulka && f10.promienNowej == 32.f && f10.skalaPredkosci == 0.5f);

    DecyzjaFali f11 = obliczFaleCo10s(110.f, stan);
    assert(!f11.duzaKulka && f11.promienNowej == 16.f && f11.skalaPredkosci == 1.f);

    // Przyspieszenie liniowe z zachowaniem znaku
    float vx = 200.f, vy = -150.f;
    zastosujPrzyspieszenieLiniowe(vx, vy, 25.f);
    assert(vx == 225.f && vy == -175.f);

    std::cout << "Wszystkie testy logiki przeszly!\n";
    return 0;
}
