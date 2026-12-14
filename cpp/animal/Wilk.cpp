//
// Created by cypri on 11.04.2026.
//

#include "Wilk.h"
// Wywołujemy konstruktor Animal podając z góry ustaloną siłę (9) i inicjatywę (5)
// Zauważ, że w Animal nie było inicjatywy, więc upewnij się, że konstruktor Animal
// przekazuje ją wyżej do Organism!
Wolf::Wolf(int x, int y) : Animal(x, y, 9) { // Jeśli w Animal nie ustawiłeś inicjatywy, zróbmy to poprawnie
    this->initiative = 5;
}

char Wolf::draw() {
    return 'W';

}
Animal* Wolf::spawnChild(int newX, int newY) {
    return new Wolf(newX, newY);
}