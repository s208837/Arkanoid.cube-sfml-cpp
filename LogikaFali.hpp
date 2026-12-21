#pragma once

struct DecyzjaFali {
    bool dodajKulke = false;
    float promienNowej = 16.f;
    float skalaPredkosci = 1.f;
    bool duzaKulka = false;
    bool przyspieszWszystkie = false;
    float krokPrzyspieszenia = 0.f;
    bool nowyDodatekPredkosci = false;
};

struct StanFali {
    bool dodajKulkeNaprzemiennie = true;
    float dodatekPredkosci = 0.f;
    int licznikKulekPo100s = 0;
    const float bazoweVx = 220.f;
    const float bazoweVy = 170.f;
    const float przyrostFali = 25.f;
    const float maxDodatek = 225.f;
};

DecyzjaFali obliczFaleCo10s(float czasGry, StanFali& stan);
float obliczKrokPrzyspieszenia(StanFali& stan);
void zastosujPrzyspieszenieLiniowe(float& vx, float& vy, float przyrost);
