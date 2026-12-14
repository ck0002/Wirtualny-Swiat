//
// Created by cypri on 22.04.2026.
//

#include <iostream>
#include <conio.h>   // Systemowe przechwytywanie klawiszy (Windows)
#include <cstdlib>   // Generator liczb pseudolosowych (PRNG)
#include <ctime>     // Zarządzanie czasem systemu

// ==============================================================================
// --- ZALEŻNOŚCI ARCHITEKTURY ---
// ==============================================================================
#include "World.h"
#include "Human.h"

// --- Fauna ---
#include "animal/Wilk.h"
#include "animal/Sheep.h"
#include "animal/Fox.h"
#include "animal/Turtle.h"
#include "animal/Antelope.h"

// --- Flora ---
#include "plant/Grass.h"
#include "plant/Dandelion.h"
#include "plant/Guarana.h"
#include "plant/Belladonna.h"
#include "plant/Hogweed.h"

using namespace std;

int main() {
    // 1. Inicjalizacja ziarna losowości (PRNG Seed)
    // Pobiera aktualny czas procesora, gwarantując, że każde uruchomienie gry będzie unikalne.
    srand(static_cast<unsigned int>(time(nullptr)));

    // 2. Konfiguracja i alokacja instancji silnika
    int mapWidth = 30;
    int mapHeight = 15;
    World world(mapWidth, mapHeight);

    // 3. Inicjalizacja Gracza (Jednostka unikalna)
    Human* player = new Human(mapWidth / 2, mapHeight / 2);
    world.addOrganism(player);

    // 4. Generowanie ekosystemu (Populating the World)
    // Zastosowano odpowiednie proporcje (więcej ofiar niż drapieżników), aby uniknąć szybkiego wymarcia gatunków.
    for (int i = 0; i < 8; ++i)  world.addOrganism(new Wolf(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 15; ++i) world.addOrganism(new Sheep(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 6; ++i)  world.addOrganism(new Fox(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 5; ++i)  world.addOrganism(new Turtle(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 8; ++i)  world.addOrganism(new Antelope(rand() % mapWidth, rand() % mapHeight));

    for (int i = 0; i < 20; ++i) world.addOrganism(new Grass(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 10; ++i) world.addOrganism(new Dandelion(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 5; ++i)  world.addOrganism(new Guarana(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 3; ++i)  world.addOrganism(new Belladonna(rand() % mapWidth, rand() % mapHeight));
    for (int i = 0; i < 3; ++i)  world.addOrganism(new Hogweed(rand() % mapWidth, rand() % mapHeight));

    bool gameRunning = true;

    // ==============================================================================
    // --- GŁÓWNA PĘTLA GRY (MAIN GAME LOOP) ---
    // ==============================================================================
    while (gameRunning) {

        // --- FAZA 1: RENDEROWANIE (Draw) ---
        system("cls"); // Czyszczenie bufora konsoli

        cout << "==================================================" << endl;
        cout << " Cyprian Ksiezopolski | Indeks: 208132 | TURA: " << world.getTurn() << endl;
        cout << "==================================================" << endl;

        world.drawWorld();
        world.draw_logs();
        world.clean_logs(); // Czyszczenie kolejki logów po ich wyświetleniu

        cout << "\nSterowanie: [Strzalki] - Ruch | [R] - Tarcza Alzura | [S] - Zapis | [L] - Odczyt | [Q] - Wyjscie\n";

        if (player->isDead()) {
            cout << "\n!!! CZLOWIEK NIE ZYJE. WCISNIJ DOWOLNY KLAWISZ, BY OGLADAC DALEJ LUB 'Q', BY WYJSC !!!\n";
        }

        // --- FAZA 2: OBSŁUGA WEJŚCIA (Input Handling) ---
        int key = _getch(); // Zatrzymuje pętlę i czeka na zdarzenie klawiatury

        // Architektura Windows: Klawisze specjalne (np. strzałki) wysyłają 2 bajty informacji.
        // Pierwszy to zawsze 224 (lub 0), a drugi identyfikuje konkretną strzałkę.
        if (key == 224 || key == 0) {
            key = _getch(); // Pobranie drugiego bajtu

            if (!player->isDead()) {
                switch (key) {
                    case 72: player->setNextMove(0, -1); break; // Góra
                    case 80: player->setNextMove(0, 1); break;  // Dół
                    case 75: player->setNextMove(-1, 0); break; // Lewo
                    case 77: player->setNextMove(1, 0); break;  // Prawo
                }
            }
        }
        else {
            switch (key) {
                case 'q': case 'Q':
                    gameRunning = false;
                    continue;
                case 'r': case 'R':
                    if (!player->isDead()) player->activateAbility();
                    break;
                case 's': case 'S':
                    world.save_to_file();
                    cout << "Wcisnij dowolny klawisz, by kontynuowac..." << endl;
                    _getch();
                    break;
                case 'l': case 'L':
                    world.load_from_file();
                    cout << "Wcisnij dowolny klawisz, by kontynuowac..." << endl;
                    _getch();
                    break;
            }
        }

        // --- FAZA 3: AKTUALIZACJA LOGIKI (Update) ---
        // Wywołanie pełnego cyklu życia ekosystemu
        world.takeTurn();
    }

    return 0;
}