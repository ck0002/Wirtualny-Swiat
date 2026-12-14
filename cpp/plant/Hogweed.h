//
// Created by cypri on 14.04.2026.
//

#ifndef PROJEKT_WYSPA_HOGWEED_H
#define PROJEKT_WYSPA_HOGWEED_H
#include "../Plant.h"


class Hogweed : public Plant {
protected:
    Plant* spawnChild(int newX, int newY) override;
public:
    Hogweed(int x, int y);
    ~Hogweed() override = default;
    char draw() override;

    // Nadpisujemy OBA zachowania - truje po wejściu na nią i truje oparami dookoła
    void action() override;
    void collisions(Organism* other) override;
};


#endif //PROJEKT_WYSPA_HOGWEED_H