//
// Created by cypri on 11.04.2026.
//

#include "Dandelion.h"

// Mlecz ma siłę 0. Inicjatywę z Plant dostaje domyślnie na 0.
Dandelion::Dandelion(int x, int y) : Plant(x, y, 0) {
}

char Dandelion::draw() {
    return 'M'; // M jak Mlecz
}

Plant* Dandelion::spawnChild(int newX, int newY) {
    return new Dandelion(newX, newY);
}

void Dandelion::action() {
    // Mlecz podejmuje 3 próby rozsiania się.
    // Wystarczy po prostu 3 razy z rzędu wywołać akcję z klasy bazowej!
    for (int i = 0; i < 3; ++i) {
        Plant::action();
    }
}