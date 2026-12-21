#include "Kulka.hpp"
#include "LogikaFali.hpp"

Kulka::Kulka(float r, float startX, float startY, float predkoscX, float predkoscY)
    : ksztalt(r), x(startX), y(startY), promien(r), vx(predkoscX), vy(predkoscY), aktywna(true) {
    ksztalt.setPosition({x, y});
    ksztalt.setFillColor(sf::Color::Red);
}

void Kulka::aktualizuj(float dt, sf::Vector2u rozmiarOkna) {
    if (!aktywna) return;

    x += vx * dt;
    y += vy * dt;

    float srednica = 2.f * promien;

    if (x < 0.f) {
        x = 0.f;
        vx = -vx;
    } else if (x + srednica > static_cast<float>(rozmiarOkna.x)) {
        x = static_cast<float>(rozmiarOkna.x) - srednica;
        vx = -vx;
    }

    if (y < 0.f) {
        y = 0.f;
        vy = -vy;
    } else if (y + srednica > static_cast<float>(rozmiarOkna.y)) {
        y = static_cast<float>(rozmiarOkna.y) - srednica;
        vy = -vy;
    }

    ksztalt.setPosition({x, y});
}

void Kulka::przyspieszLiniowo(float przyrost) {
    zastosujPrzyspieszenieLiniowe(vx, vy, przyrost);
}

void Kulka::rysuj(sf::RenderWindow& okno) const {
    if (!aktywna) return;
    okno.draw(ksztalt);
}

void Kulka::zniszcz() {
    aktywna = false;
}

bool Kulka::czyAktywna() const {
    return aktywna;
}

sf::FloatRect Kulka::pobierzGranice() const {
    float srednica = 2.f * promien;
    return sf::FloatRect({x, y}, {srednica, srednica});
}
