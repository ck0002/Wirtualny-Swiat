//
// Created by cypri on 11.04.2026.
//

#include "Turtle.h"
#include <cstdlib>
// Żółw ma siłę 2 i inicjatywę 1
Turtle::Turtle(int x, int y) : Animal(x, y, 2) {
    this->initiative = 1;
}

char Turtle::draw() {
    return 'Z'; // Ż jak Żółw
}

Animal* Turtle::spawnChild(int newX, int newY) {
    return new Turtle(newX, newY);
}

void Turtle::action() {
    // Losujemy liczbę od 0 do 99
    int random = std::rand() % 100;

    // Tylko w 25% przypadków (liczby 0-24) żółw wykonuje ruch
    if (random < 25) {
        // Jeśli się rusza, używamy domyślnego ruchu z klasy Animal
        Animal::action();
    }
    // W przeciwnym razie (75%) żółw zostaje w miejscu - nie robimy nic!
}

bool Turtle::hasDeflectedAttack(Organism* attacker) {
    // Żółw odbija ataki napastników, których siła jest mniejsza niż 5
    if (attacker->getStrength() < 5) {
        return true;
    }
    // Jeśli atakujący ma siłę 5 lub więcej (np. Wilk ma 9), pancerz pęka
    return false;
}