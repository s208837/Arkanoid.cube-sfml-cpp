#pragma once
#include "Gracz.hpp"
#include "Kulka.hpp"
#include "LogikaFali.hpp"
#include "ZlotyTrojkat.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

class SilnikGry {
private:
    sf::RenderWindow okno;
    Gracz gracz;
    std::vector<Kulka> kulki;
    ZlotyTrojkat trojkat;

    StanFali stanFali;
    float czasGry = 0.f;
    float czasFali = 0.f;
    float czasPrzyspieszenia = 0.f;
    float czasTrojkata = 0.f;
    float czasMocy = 0.f;
    int ostatniaSekundaMocy = 0;

    float spawnX[4] = {150.f, 600.f, 220.f, 550.f};
    float spawnY[4] = {120.f, 140.f, 440.f, 420.f};
    int indeksSpawnu = 0;

    static bool czyNachodza(const sf::FloatRect& a, const sf::FloatRect& b);
    void przetwarzajZdarzenia();
    void aktualizujTimery(float dt);
    void aktualizujKolizje(bool mocAktywna);
    void usunZniszczoneKulki();
    void rysujScene();

public:
    SilnikGry();
    void uruchom();
};
