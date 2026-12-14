//
// Created by cypri on 14.04.2026.
//

#ifndef PROJEKT_WYSPA_HUMAN_H
#define PROJEKT_WYSPA_HUMAN_H

#include "Animal.h"

/**
 * Unikalna jednostka sterowana przez gracza.
 * Zastępuje losowy ruch autonomiczny systemem intencji ruchu (buforowanie wejścia)
 * oraz implementuje aktywną umiejętność obronną ("Tarcza Alzura") z systemem odnowienia.
 */
class Human : public Animal {
private:
    // ==============================================================================
    // --- BUFOROWANIE RUCHU (Intencje Gracza) ---
    // ==============================================================================
    // Człowiek nie losuje ruchu podczas swojej tury. Ruch jest deklarowany zewnętrznie
    // przez kontroler (klawiaturę) i "czeka" w tych zmiennych na realizację w action().
    int dx;
    int dy;

    // ==============================================================================
    // --- STAN UMIEJĘTNOŚCI SPECJALNEJ ---
    // ==============================================================================
    int abilityDuration; // Tury pozostałe do wyłączenia tarczy
    int abilityCooldown; // Tury pozostałe do możliwości ponownego włączenia tarczy

protected:
    // Wymuszone przez interfejs abstrakcyjny klasy Animal.
    // Z racji faktu, że na mapie występuje tylko jeden unikalny gracz,
    // metoda ta implementuje bezpiecznik (zwraca nullptr), zapobiegając klonowaniu gracza.
    Animal* spawnChild(int newX, int newY) override;

public:
    // ==============================================================================
    // --- CYKL ŻYCIA ---
    // ==============================================================================
    Human(int x, int y);
    ~Human() override = default;

    // ==============================================================================
    // --- IMPLEMENTACJA INTERFEJSU SILNIKA ---
    // ==============================================================================
    char draw() override;

    // Realizuje zbuforowany ruch z dx/dy oraz zarządza licznikami czasu umiejętności.
    void action() override;

    // Nadpisanie domyślnej, pasywnej obrony z klasy Organism.
    // Podpina mechanikę Tarczy Alzura pod system kolizji - w razie ataku odpycha napastnika.
    bool hasDeflectedAttack(Organism* attacker) override;

    // ==============================================================================
    // --- API STEROWANIA (Interfejs dla głównej pętli gry) ---
    // ==============================================================================
    void setNextMove(int dx, int dy);
    void activateAbility();

    // ==============================================================================
    // --- AKCESORY STANU (Wymagane do serializacji w save_to_file) ---
    // ==============================================================================
    int getAbilityDuration() const { return abilityDuration; }
    int getAbilityCooldown() const { return abilityCooldown; }
    void setAbilityDuration(int duration) { abilityDuration = duration; }
    void setAbilityCooldown(int cooldown) { abilityCooldown = cooldown; }
};

#endif //PROJEKT_WYSPA_HUMAN_H