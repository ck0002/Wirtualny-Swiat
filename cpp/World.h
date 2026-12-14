//
// Created by cypri on 27.03.2026.
//



#ifndef PROJEKT_WYSPA_WORLD_H
#define PROJEKT_WYSPA_WORLD_H

#include <vector>
#include <string>
#include "Organism.h"

/**
 * Klasa zarządzająca silnikiem symulacji, strukturą mapy i cyklem życia organizmów.
 */
class World {
private:
    int width;
    int height;
    int currentTurn;

    std::vector<Organism*> organisms; // Rejestr wszystkich aktywnych obiektów
    std::vector<std::string> logs;     // Bufor komunikatów o zdarzeniach w turze

public:
    World(int width, int height);
    ~World();

    // Zarządzanie logami zdarzeń
    void draw_logs() const;
    void add_log(const std::string& logsMessage);
    void clean_logs();

    // Silnik symulacji
    int getTurn() const { return currentTurn; }
    void takeTurn();             // Realizacja pełnego cyklu tury (sortowanie, akcje, starzenie)
    void addOrganism(Organism* org);
    void removeDeadOrganisms();  // Czyszczenie pamięci i usunięcie martwych jednostek z rejestru

    // Zarządzanie przestrzenią i kolizjami
    Organism* getOrganismAt(int x, int y) const;
    const std::vector<Organism*>& getOrganisms() const { return organisms; }
    bool isPositionValid(int x, int y) const;
    bool is_Empty_around(int x, int y, int& outX, int& outY) const; // Wyszukiwanie wolnego sąsiedztwa

    // Interfejs i system zapisu
    void drawWorld() const;
    void save_to_file() const;
    void load_from_file();
};

#endif