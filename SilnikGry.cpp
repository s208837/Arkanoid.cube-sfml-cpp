#include "SilnikGry.hpp"
#include <algorithm>
#include <iostream>
#include <optional>

SilnikGry::SilnikGry()
    : okno(sf::VideoMode({800, 600}), "Mini gra - zloty trojkat"),
      gracz(30.f, 385.f, 285.f, 260.f),
      trojkat(18.f, 500.f, 250.f) {
    okno.setFramerateLimit(60);
    kulki.push_back(Kulka(16.f, 60.f, 60.f, stanFali.bazoweVx, stanFali.bazoweVy));
}

bool SilnikGry::czyNachodza(const sf::FloatRect& a, const sf::FloatRect& b) {
    return (a.position.x < b.position.x + b.size.x) &&
           (a.position.x + a.size.x > b.position.x) &&
           (a.position.y < b.position.y + b.size.y) &&
           (a.position.y + a.size.y > b.position.y);
}

void SilnikGry::przetwarzajZdarzenia() {
    while (const std::optional event = okno.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            okno.close();
        }
    }
}

void SilnikGry::aktualizujTimery(float dt) {
    czasGry += dt;

    czasFali += dt;
    if (czasFali >= 10.f) {
        czasFali = 0.f;
        std::cout << "Minelo: " << static_cast<int>(czasGry) << "s" << '\n';

        DecyzjaFali decyzja = obliczFaleCo10s(czasGry, stanFali);

        if (decyzja.dodajKulke) {
            kulki.push_back(Kulka(
                decyzja.promienNowej,
                60.f,
                60.f,
                (stanFali.bazoweVx + stanFali.dodatekPredkosci) * decyzja.skalaPredkosci,
                (stanFali.bazoweVy + stanFali.dodatekPredkosci) * decyzja.skalaPredkosci
            ));
            if (decyzja.duzaKulka) {
                std::cout << "Nowa DUZA i wolniejsza kulka! Liczba kulek: " << kulki.size() << '\n';
            } else {
                std::cout << "Nowa kulka! Liczba kulek: " << kulki.size() << '\n';
            }
        }

        if (decyzja.przyspieszWszystkie) {
            for (Kulka& kulka : kulki) {
                kulka.przyspieszLiniowo(decyzja.krokPrzyspieszenia);
            }
            std::cout << "Przyspieszenie!" << '\n';
        }
    }

    if (czasGry >= 60.f) {
        czasPrzyspieszenia += dt;
        if (czasPrzyspieszenia >= 40.f) {
            czasPrzyspieszenia = 0.f;
            float krok = obliczKrokPrzyspieszenia(stanFali);
            if (krok > 0.f) {
                for (Kulka& kulka : kulki) {
                    kulka.przyspieszLiniowo(krok);
                }
            }
            std::cout << "Przyspieszenie (co 40s)!" << '\n';
        }
    }

    czasTrojkata += dt;
    if (czasTrojkata >= 20.f) {
        czasTrojkata = 0.f;
        trojkat.pojawSie(spawnX[indeksSpawnu], spawnY[indeksSpawnu]);
        indeksSpawnu = (indeksSpawnu + 1) % 4;
        std::cout << "Pojawil sie zloty trojkat!" << '\n';
    }

    if (czasMocy > 0.f) {
        czasMocy -= dt;
        if (czasMocy < 0.f) czasMocy = 0.f;

        int sekundy = (czasMocy == 0.f) ? 0 : (static_cast<int>(czasMocy) + 1);
        if (sekundy != ostatniaSekundaMocy) {
            ostatniaSekundaMocy = sekundy;
            if (sekundy > 0) {
                std::cout << "Moc konczy sie za: " << sekundy << "s" << '\n';
            } else {
                std::cout << "Moc zakonczona!" << '\n';
            }
        }
    }
}

void SilnikGry::aktualizujKolizje(bool mocAktywna) {
    sf::FloatRect graniceGracza = gracz.pobierzGranice();

    if (trojkat.czyAktywny() && czyNachodza(graniceGracza, trojkat.pobierzGranice())) {
        trojkat.zbierz();
        czasMocy = 10.f;
        ostatniaSekundaMocy = 0;
        std::cout << "Zabrano zloty trojkat! Moc przez 10s" << '\n';
    }

    for (Kulka& kulka : kulki) {
        if (!kulka.czyAktywna()) continue;
        if (czyNachodza(graniceGracza, kulka.pobierzGranice())) {
            std::cout << "HIT" << '\n';
            if (mocAktywna) {
                kulka.zniszcz();
            } else {
                okno.close();
                break;
            }
        }
    }
}

void SilnikGry::usunZniszczoneKulki() {
    kulki.erase(
        std::remove_if(kulki.begin(), kulki.end(), [](const Kulka& k) { return !k.czyAktywna(); }),
        kulki.end()
    );
}

void SilnikGry::rysujScene() {
    okno.clear(sf::Color::Black);
    trojkat.rysuj(okno);
    for (const Kulka& kulka : kulki) {
        kulka.rysuj(okno);
    }
    gracz.rysuj(okno);
    okno.display();
}

void SilnikGry::uruchom() {
    sf::Clock zegar;

    while (okno.isOpen()) {
        przetwarzajZdarzenia();

        float dt = zegar.restart().asSeconds();
        aktualizujTimery(dt);

        bool mocAktywna = (czasMocy > 0.f);
        gracz.aktualizuj(dt, okno.getSize(), mocAktywna, czasMocy);
        for (Kulka& kulka : kulki) {
            kulka.aktualizuj(dt, okno.getSize());
        }

        aktualizujKolizje(mocAktywna);
        usunZniszczoneKulki();
        rysujScene();
    }
}
