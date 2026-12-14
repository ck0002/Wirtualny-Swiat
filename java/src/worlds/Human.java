package worlds;

import java.util.List;

public class Human extends Animal {

    // Bufor wektora ruchu sterowanego z poziomu UI (klawiatury)
    private Position nextMove = null;

    // Rejestry stanu dla umiejętności specjalnej "Tarcza Alzura"
    private int abilityActiveTimer = 0;
    private int abilityCooldown = 0;

    // Inicjalizacja instancji gracza z domyślnymi parametrami: siła = 5, inicjatywa = 4
    public Human(Position position, World world) {
        super(position, world, 5, 4);
    }

    // ==========================================================
    // AKCESORY STANU (Wykorzystywane w procesie serializacji/zapisu)
    // ==========================================================

    public int getAbilityActiveTimer() { return abilityActiveTimer; }
    public void setAbilityActiveTimer(int abilityActiveTimer) { this.abilityActiveTimer = abilityActiveTimer; }

    public int getAbilityCooldown() { return abilityCooldown; }
    public void setAbilityCooldown(int abilityCooldown) { this.abilityCooldown = abilityCooldown; }

    // ==========================================================
    // KONTROLERY ZEWNĘTRZNE (Interfejs dla Event Dispatch Thread / KeyListener)
    // ==========================================================

    // Wstrzyknięcie zdekodowanego wektora ruchu z kontrolera GUI
    public void setNextMove(Position nextMove) {
        this.nextMove = nextMove;
    }

    // Aktywacja umiejętności po weryfikacji warunków (brak aktywnego działania i cooldownu)
    public void activateAbility() {
        if (abilityCooldown == 0 && abilityActiveTimer == 0) {
            abilityActiveTimer = 5;
            System.out.println("Aktywowano Tarczę Alzura!");
        }
    }

    // ==========================================================
    // IMPLEMENTACJA MASZYNY STANU I RUCHU
    // ==========================================================

    @Override
    public void action() {
        // Faza 1: Aktualizacja maszyn stanu dla cyklu życia umiejętności specjalnej
        if (abilityActiveTimer > 0) {
            abilityActiveTimer--;
            if (abilityActiveTimer == 0) {
                abilityCooldown = 5; // Inicjacja okresu stygnięcia (cooldown) po wygaśnięciu efektu
            }
        } else if (abilityCooldown > 0) {
            abilityCooldown--;
        }

        // Faza 2: Walidacja i wykonanie zbuforowanego wektora ruchu
        if (nextMove != null) {
            if (world.getMap().isPositionValid(nextMove)) {
                Organism other = world.getOrganismAt(nextMove);

                // Bufor pozycji początkowej do weryfikacji post-kolizyjnej
                Position originalPosition = this.position;

                // Ewaluacja kolizji docelowej
                if (other != null && other != this && !other.isDead()) {

                    // Mechanika ofensywnego wykorzystania Tarczy Alzura (odpychanie)
                    if (abilityActiveTimer > 0 && other instanceof Animal) {
                        world.addLog("Tarcza Alzura odpycha " + other.draw() + " z drogi!");
                        this.deflectsAttack(other); // Delegacja do własnego mechanizmu obronnego
                    } else {
                        // Standardowa ewaluacja interakcji
                        other.collision(this);
                    }
                }

                // Aktualizacja pozycji po weryfikacji przeżycia i braku modyfikacji zewnętrznych
                if (!this.isDead() && this.position == originalPosition) {
                    this.position = nextMove;
                }
            }
            // Wyczyszczenie bufora ruchu po przetworzeniu tury
            nextMove = null;
        }
    }

    // ==========================================================
    // POLIMORFICZNE HOOKI (Cechy gatunkowe i umiejętności)
    // ==========================================================

    // Implementacja Tarczy Alzura: relokacja napastnika na wolne, sąsiadujące pole
    @Override
    public boolean deflectsAttack(Organism attacker) {
        if (abilityActiveTimer > 0) {
            List<Position> neighbors = world.getMap().getNeighbors(this.position);

            // Próba znalezienia wolnego węzła dla odrzucanego napastnika
            for (Position pos : neighbors) {
                if (world.getOrganismAt(pos) == null) {
                    attacker.setPosition(pos);
                    return true; // Sukces relokacji, atak zneutralizowany
                }
            }
            // Fallback: brak miejsca na relokację, jednak tarcza nadal absorbuje obrażenia
            return true;
        }
        return false; // Tarcza nieaktywna, domyślna ewaluacja walki
    }

    // Identyfikator gatunkowy dla systemu renderowania i strumienia logów
    @Override
    public String draw() {
        return "Human";
    }

    // Nadpisanie i zablokowanie mechaniki rozmnażania dla bytu sterowanego przez gracza
    @Override
    protected Animal spawnChild(Position position) {
        return null;
    }
}