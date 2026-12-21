#include "Gracz.hpp"

Gracz::Gracz(float rozmiar, float startX, float startY, float v)
    : ksztalt({rozmiar, rozmiar}), x(startX), y(startY), bok(rozmiar), szybkosc(v), czasMigania(0.f) {
    ksztalt.setPosition({x, y});
    ksztalt.setFillColor(sf::Color(100, 180, 255));
}

void Gracz::aktualizuj(float dt, sf::Vector2u rozmiarOkna, bool mocAktywna, float czasMocy) {
    float dx = 0.f;
    float dy = 0.f;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
        dx -= szybkosc * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
        dx += szybkosc * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        dy -= szybkosc * dt;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        dy += szybkosc * dt;
    }

    x += dx;
    y += dy;

    if (x < 0.f) x = 0.f;
    if (y < 0.f) y = 0.f;
    if (x + bok > static_cast<float>(rozmiarOkna.x)) x = static_cast<float>(rozmiarOkna.x) - bok;
    if (y + bok > static_cast<float>(rozmiarOkna.y)) y = static_cast<float>(rozmiarOkna.y) - bok;

    ksztalt.setPosition({x, y});

    const sf::Color jasnoniebieski(100, 180, 255);
    const sf::Color zloty(255, 215, 0);

    if (!mocAktywna) {
        czasMigania = 0.f;
        ksztalt.setFillColor(jasnoniebieski);
    } else if (czasMocy <= 3.f) {
        czasMigania += dt;
        int faza = static_cast<int>(czasMigania / 0.25f);
        ksztalt.setFillColor((faza % 2 == 0) ? zloty : jasnoniebieski);
    } else {
        czasMigania = 0.f;
        ksztalt.setFillColor(zloty);
    }
}

void Gracz::rysuj(sf::RenderWindow& okno) const {
    okno.draw(ksztalt);
}

sf::FloatRect Gracz::pobierzGranice() const {
    return sf::FloatRect({x, y}, {bok, bok});
}
