#include "LogikaFali.hpp"

float obliczKrokPrzyspieszenia(StanFali& stan) {
    if (stan.dodatekPredkosci >= stan.maxDodatek) {
        return 0.f;
    }
    float nowyDodatek = stan.dodatekPredkosci + stan.przyrostFali;
    if (nowyDodatek > stan.maxDodatek) {
        nowyDodatek = stan.maxDodatek;
    }
    float krok = nowyDodatek - stan.dodatekPredkosci;
    stan.dodatekPredkosci = nowyDodatek;
    return krok;
}

DecyzjaFali obliczFaleCo10s(float czasGry, StanFali& stan) {
    DecyzjaFali decyzja;

    if (czasGry >= 100.f) {
        if (stan.licznikKulekPo100s % 2 == 0) {
            decyzja.promienNowej = 32.f;
            decyzja.skalaPredkosci = 0.5f;
            decyzja.duzaKulka = true;
        }
        stan.licznikKulekPo100s++;
    }

    if (czasGry >= 60.f) {
        decyzja.dodajKulke = true;
    } else if (czasGry >= 30.f) {
        decyzja.dodajKulke = true;
        float krok = obliczKrokPrzyspieszenia(stan);
        if (krok > 0.f) {
            decyzja.przyspieszWszystkie = true;
            decyzja.krokPrzyspieszenia = krok;
            decyzja.nowyDodatekPredkosci = true;
        }
    } else if (stan.dodajKulkeNaprzemiennie) {
        decyzja.dodajKulke = true;
        stan.dodajKulkeNaprzemiennie = false;
    } else {
        float krok = obliczKrokPrzyspieszenia(stan);
        if (krok > 0.f) {
            decyzja.przyspieszWszystkie = true;
            decyzja.krokPrzyspieszenia = krok;
            decyzja.nowyDodatekPredkosci = true;
        }
        stan.dodajKulkeNaprzemiennie = true;
    }

    return decyzja;
}

void zastosujPrzyspieszenieLiniowe(float& vx, float& vy, float przyrost) {
    if (vx >= 0.f) vx += przyrost;
    else vx -= przyrost;

    if (vy >= 0.f) vy += przyrost;
    else vy -= przyrost;
}
