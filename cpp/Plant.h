//
// Created by cypri on 9.04.2026.
//

#ifndef PROJEKT_WYSPA_PLANT_H
#define PROJEKT_WYSPA_PLANT_H

#include "Organism.h"

/**
 * Pośrednia klasa abstrakcyjna dla wszystkich bytów pasywnych (Roślin).
 * Definiuje domyślne zachowanie roślin: brak interakcji ofensywnych (inicjatywa = 0),
 * pasywne poddawanie się konsumpcji oraz autonomiczny mechanizm rozsiewania się (action).
 */
class Plant : public Organism {
protected:
    // ==============================================================================
    // --- ATRYBUTY GATUNKOWE ---
    // ==============================================================================
    // Procentowa szansa (0-100) na udaną próbę rozsiania w pojedynczej turze.
    // Pozwala na balansowanie tempa zarastania mapy (np. szybki Mlecz vs wolna Trawa).
    int spreadProbability;

    // ==============================================================================
    // --- WZORZEC FACTORY METHOD (Polimorficzne rozsiewanie) ---
    // ==============================================================================
    // Wymusza na konkretnych gatunkach flory dostarczenie mechanizmu generowania nasion.
    // Wykorzystywane przez domyślną metodę action() podczas udanej próby wzrostu.
    virtual Plant* spawnChild(int newX, int newY) = 0;

public:
    // ==============================================================================
    // --- CYKL ŻYCIA ---
    // ==============================================================================
    // Zgodnie z zasadami ekosystemu, rośliny zawsze posiadają inicjatywę twardo ustawioną na 0.
    Plant(int x, int y, int strength, int spreadProbability = 1);
    ~Plant() override = default;

    // ==============================================================================
    // --- IMPLEMENTACJA INTERFEJSU SILNIKA ---
    // ==============================================================================

    // Próba autonomicznego rozsiania się na wolne, sąsiadujące pole
    void action() override;

    // Domyślna logika bycia zjedzonym. W tej relacji roślina to zawsze OBROŃCA (this).
    // Roślina ginie (die()), a napastnik bez walki zajmuje jej pole.
    void collisions(Organism* other) override;
};

#endif //PROJEKT_WYSPA_PLANT_H