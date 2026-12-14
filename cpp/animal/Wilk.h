//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_WILK_H
#define PROJEKT_WYSPA_WILK_H
#include "../Animal.h"


class Wolf : public Animal {
public:
    // Wilk potrzebuje tylko konstruktora i swojej literki
    Wolf(int x, int y);
    ~Wolf() override = default;

    char draw() override;
protected:
    Animal* spawnChild(int newX, int newY) override;
};

#endif //PROJEKT_WYSPA_WILK_H