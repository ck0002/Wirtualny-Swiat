//
// Created by cypri on 11.04.2026.
//

#ifndef PROJEKT_WYSPA_ANTELOPE_H
#define PROJEKT_WYSPA_ANTELOPE_H

#include "../Animal.h"

class Antelope : public Animal {
protected:
    Animal* spawnChild(int newX, int newY) override;

public:
    Antelope(int x, int y);
    ~Antelope() override = default;

    char draw() override;

    // Nadpisujemy ruch (zasięg 2 pola)
    void action() override;

    // Nadpisujemy obronę/walkę (50% szans na ucieczkę)
    bool isEscaping() override;
};

#endif //PROJEKT_WYSPA_ANTELOPE_H