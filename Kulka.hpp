#pragma once
#include <SFML/Graphics.hpp>

class Kulka {
private:
    sf::CircleShape ksztalt;
    float x;
    float y;
    float promien;
    float vx;
    float vy;
    bool aktywna;

public:
    Kulka(float r, float startX, float startY, float predkoscX, float predkoscY);

    void aktualizuj(float dt, sf::Vector2u rozmiarOkna);
    void przyspieszLiniowo(float przyrost);
    void rysuj(sf::RenderWindow& okno) const;
    void zniszcz();
    bool czyAktywna() const;
    sf::FloatRect pobierzGranice() const;
};
