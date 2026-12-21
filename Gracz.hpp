#pragma once
#include <SFML/Graphics.hpp>

class Gracz {
private:
    sf::RectangleShape ksztalt;
    float x;
    float y;
    float bok;
    float szybkosc;
    float czasMigania;

public:
    Gracz(float rozmiar, float startX, float startY, float v);

    void aktualizuj(float dt, sf::Vector2u rozmiarOkna, bool mocAktywna, float czasMocy);
    void rysuj(sf::RenderWindow& okno) const;
    sf::FloatRect pobierzGranice() const;
};
