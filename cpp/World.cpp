//
// Created by cypri on 27.03.2026.
//

#include "World.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// Nagłówki wszystkich gatunków wymagane do prawidłowego wczytywania gry (polimorfizm)
#include "Human.h"
#include "animal/Wilk.h"
#include "animal/Sheep.h"
#include "animal/Fox.h"
#include "animal/Turtle.h"
#include "animal/Antelope.h"
#include "plant/Grass.h"
#include "plant/Dandelion.h"
#include "plant/Guarana.h"
#include "plant/Belladonna.h"
#include "plant/Hogweed.h"

// ==============================================================================
// --- 1. CYKL ŻYCIA (KONSTRUKTOR I DESTRUKTOR) ---
// ==============================================================================

World::World(int width, int height) : width(width), height(height), currentTurn(1) {}

World::~World() {
    // Ręczne zwalnianie pamięci sterty. Zapobiega wyciekom pamięci (memory leaks),
    // usuwając wszystkie obiekty polimorficzne podpięte pod wektor.
    for (Organism* org : organisms) {
        delete org;
    }
    organisms.clear();
}

// ==============================================================================
// --- 2. SILNIK SYMULACJI (ENGINE) ---
// ==============================================================================

void World::addOrganism(Organism* org) {
    org->setWorld(this); // Nadanie organizmowi kontekstu (możliwość czytania mapy)
    organisms.push_back(org);
}

void World::removeDeadOrganisms() {
    // Bezpieczne usuwanie elementów z wektora za pomocą iteratora.
    // Zwykła pętla for mogłaby doprowadzić do wyjścia poza zakres (Out of Bounds).
    for (auto it = organisms.begin(); it != organisms.end(); ) {
        if ((*it)->isDead()) {
            delete *it;               // Zwolnienie pamięci obiektu
            it = organisms.erase(it); // Usunięcie wskaźnika z wektora
        } else {
            ++it;
        }
    }
}

void World::takeTurn() {
    // 1. Czyszczenie przed turą (np. zjedzeni w poprzedniej turze)
    removeDeadOrganisms();

    // 2. Ustalanie kolejki ruchów
    // Sortowanie priorytetowe: najwyższa inicjatywa, a przy remisie najstarszy wiek.
    std::sort(organisms.begin(), organisms.end(), [](Organism* a, Organism* b) {
        if (a->getInitiative() != b->getInitiative()) {
            return a->getInitiative() > b->getInitiative();
        }
        return a->getAge() > b->getAge();
    });

    // 3. Faza Ruchu
    // ZAMROŻENIE ROZMIARU: Zapamiętujemy początkową liczbę zwierząt.
    // Zapobiega to reakcji łańcuchowej (rozmnażanie w nieskończoność w tej samej turze).
    size_t currentSize = organisms.size();

    for (size_t i = 0; i < currentSize; ++i) {
        // Zabezpieczenie: Ruch wykonują tylko żyjące obiekty oraz te,
        // które nie narodziły się w tej konkretnej turze (wiek > 0).
        if (!organisms[i]->isDead() && organisms[i]->getAge() > 0) {
            organisms[i]->action();
        }
    }

    // 4. Faza Starzenia
    // Dopiero po zakończeniu wszystkich akcji starzejemy wszystkie obiekty.
    // Dzięki temu noworodki z tej tury w następnej będą miały wiek 1 i zaczną się ruszać.
    for (Organism* org : organisms) {
        org->incrementAge();
    }

    currentTurn++;
}

// ==============================================================================
// --- 3. ZARZĄDZANIE PRZESTRZENIĄ (OCCUPANCY) ---
// ==============================================================================

Organism* World::getOrganismAt(int x, int y) const {
    // Przeszukujemy rejestr ignorując byty, które zginęły, ale jeszcze nie zostały usunięte
    for (Organism* org : organisms) {
        if (org->getX() == x && org->getY() == y && !org->isDead()) {
            return org;
        }
    }
    return nullptr;
}

bool World::isPositionValid(int x, int y) const {
    return (x >= 0 && x < width && y >= 0 && y < height);
}

bool World::is_Empty_around(int x, int y, int &outX, int &outY) const {
    std::vector<std::pair<int, int>> freeSpots;

    // Tablice przesunięć dla 8 kierunków (N, S, E, W, NW, NE, SW, SE)
    int dx[] = {0, 0, 1, -1, 1, -1, -1, 1};
    int dy[] = {-1, 1, 1, 1, -1, -1, 0, 0};

    // Zbieramy wszystkie wolne sąsiadujące pola
    for (int i = 0; i < 8; ++i) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        if (isPositionValid(nx, ny) && getOrganismAt(nx, ny) == nullptr) {
            freeSpots.push_back({nx, ny});
        }
    }

    if (freeSpots.empty()) return false;

    // Losowy wybór pola ucieczki/rozmnażania
    int randomIndex = rand() % freeSpots.size();
    outX = freeSpots[randomIndex].first;
    outY = freeSpots[randomIndex].second;

    return true;
}

// ==============================================================================
// --- 4. INTERFEJS I LOGI (I/O) ---
// ==============================================================================

void World::drawWorld() const {
    // Rysowanie górnej ramki
    for (int i = 0; i < width + 2; ++i) std::cout << "#";
    std::cout << "\n";

    // Rysowanie rzędów mapy
    for (int y = 0; y < height; ++y) {
        std::cout << "#";
        for (int x = 0; x < width; ++x) {
            Organism* org = getOrganismAt(x, y);
            std::cout << (org ? org->draw() : ' ');
        }
        std::cout << "#\n";
    }

    // Rysowanie dolnej ramki
    for (int i = 0; i < width + 2; ++i) std::cout << "#";
    std::cout << "\n";
}

void World::add_log(const std::string& logsMessage) {
    logs.push_back(logsMessage);
}

void World::draw_logs() const {
    for (const auto& log : logs) {
        std::cout << log << "\n";
    }
}

void World::clean_logs() {
    logs.clear();
}

// ==============================================================================
// --- 5. SYSTEM ZAPISU I ODCZYTU (SERIALIZACJA) ---
// ==============================================================================

void World::save_to_file() const {
    std::ofstream file("zapis_gry.txt");
    if (!file.is_open()) {
        std::cout << "Blad: Nie udalo sie otworzyc pliku do zapisu!\n";
        return;
    }

    // Nagłówek pliku: Wymiary i Tura
    file << width << " " << height << " " << currentTurn << "\n";

    // Ciało pliku: Iteracja po wektorze i zapisywanie "surowych" atrybutów
    for (Organism* org : organisms) {
        if (!org->isDead()) {
            file << org->draw() << " " << org->getX() << " " << org->getY() << " "
                 << org->getStrength() << " " << org->getInitiative() << " " << org->getAge();

            // Człowiek jako unikalny wyjątek posiada dodatkowe statystyki umiejętności
            if (org->draw() == 'C') {
                Human* h = dynamic_cast<Human*>(org);
                if (h) {
                    file << " " << h->getAbilityDuration() << " " << h->getAbilityCooldown();
                }
            }
            file << "\n";
        }
    }
    file.close();
    std::cout << "Gra zostala pomyslnie zapisana.\n";
}

void World::load_from_file() {
    std::ifstream file("zapis_gry.txt");
    if (!file.is_open()) {
        std::cout << "Blad: Nie znaleziono pliku zapisu!\n";
        return;
    }

    // Usunięcie starych danych w celu uniknięcia nałożenia się gier
    for (Organism* org : organisms) delete org;
    organisms.clear();
    logs.clear();
    // FORMAT GLOBALNY (Linia 1): [Szerokosc] [Wysokosc] [AktualnaTura]
    file >> width >> height >> currentTurn;

    // FORMAT OBIEKTU (Linie kolejne): [Znak] [X] [Y] [Sila] [Inicj.] [Wiek]  -> (Dla 'C' dodatkowo: [TarczaCzas] [TarczaCooldown])
    char type;
    while (file >> type) {
        int x, y, str, init, age;
        file >> x >> y >> str >> init >> age;

        Organism* n = nullptr;

        // Fabryka obiektów (Object Factory) odtwarzająca organizmy na podstawie identyfikatora
        switch (type) {
            case 'C': n = new Human(x, y); break;
            case 'W': n = new Wolf(x, y); break;
            case 'O': n = new Sheep(x, y); break;
            case 'L': n = new Fox(x, y); break;
            case 'Z': n = new Turtle(x, y); break;
            case 'A': n = new Antelope(x, y); break;
            case 'T': n = new Grass(x, y); break;
            case 'M': n = new Dandelion(x, y); break;
            case 'G': n = new Guarana(x, y); break;
            case 'J': n = new Belladonna(x, y); break;
            case 'B': n = new Hogweed(x, y); break;
        }

        if (n) {
            n->setStrength(str);
            n->setInitiative(init);
            n->setAge(age);

            // Odtwarzanie umiejętności specjalnej
            if (type == 'C') {
                int dur, cool;
                file >> dur >> cool;
                Human* h = dynamic_cast<Human*>(n);
                if (h) {
                    h->setAbilityDuration(dur);
                    h->setAbilityCooldown(cool);
                }
            }
            this->addOrganism(n);
        }
    }
    file.close();
    std::cout << "Gra zostala wczytana pomyslnie!\n";
}