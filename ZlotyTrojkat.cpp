#include "ZlotyTrojkat.hpp"

ZlotyTrojkat::ZlotyTrojkat(float r, float startX, float startY)
    : ksztalt(r, 3), x(startX), y(startY), promien(r), aktywny(false) {
    ksztalt.setPosition({x, y});
    ksztalt.setFillColor(sf::Color(255, 215, 0));
}

void ZlotyTrojkat::pojawSie(float noweX, float noweY) {
    x = noweX;
    y = noweY;
    aktywny = true;
    ksztalt.setPosition({x, y});
}

void ZlotyTrojkat::zbierz() {
    aktywny = false;
}

void ZlotyTrojkat::rysuj(sf::RenderWindow& okno) const {
    if (!aktywny) return;
    okno.draw(ksztalt);
}

bool ZlotyTrojkat::czyAktywny() const {
    return aktywny;
}

sf::FloatRect ZlotyTrojkat::pobierzGranice() const {
    float srednica = 2.f * promien;
    return sf::FloatRect({x, y}, {srednica, srednica});
}
