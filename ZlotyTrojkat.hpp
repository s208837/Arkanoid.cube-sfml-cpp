#pragma once
#include <SFML/Graphics.hpp>

class ZlotyTrojkat {
private:
    sf::CircleShape ksztalt;
    float x;
    float y;
    float promien;
    bool aktywny;

public:
    ZlotyTrojkat(float r, float startX, float startY);

    void pojawSie(float noweX, float noweY);
    void zbierz();
    void rysuj(sf::RenderWindow& okno) const;
    bool czyAktywny() const;
    sf::FloatRect pobierzGranice() const;
};
