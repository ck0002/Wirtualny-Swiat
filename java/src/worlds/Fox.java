package worlds;

import java.util.ArrayList;
import java.util.List;

public class Fox extends Animal {

    // Inicjalizacja instancji z nadpisanymi parametrami bazowymi: siła = 3, inicjatywa = 7
    public Fox(Position position, World world) {
        super(position, world, 3, 7);
    }

    @Override
    public void action() {
        // Pobranie pełnej listy sąsiadujących węzłów przestrzeni mapy
        List<Position> neighbors = world.getMap().getNeighbors(this.position);
        List<Position> safePositions = new ArrayList<>();

        // Weryfikacja węzłów (implementacja mechaniki omijania silniejszych organizmów)
        for (Position pos : neighbors) {
            Organism other = world.getOrganismAt(pos);
            // Agregacja węzłów pustych oraz zawierających encje o sile <= sile bieżącej instancji
            if (other == null || other.getStrength() <= this.getStrength()) {
                safePositions.add(pos);
            }
        }

        // Przerwanie wywołania w przypadku braku bezpiecznych wektorów ruchu
        if (safePositions.isEmpty()) return;

        // Wyznaczenie docelowego węzła na podstawie losowej selekcji z przefiltrowanej puli
        Position nextPosition = safePositions.get(rand.nextInt(safePositions.size()));
        Organism other = world.getOrganismAt(nextPosition);

        // Bufor wektora pozycji przed ewaluacją interakcji
        Position originalPosition = this.position;

        // Inicjacja mechanizmu kolizji dla zajętych węzłów docelowych
        if (other != null && other != this && !other.isDead()) {
            other.collision(this);
        }

        // Aktualizacja macierzy stanu: wymaga zachowania statusu isDead == false
        // oraz braku modyfikacji wektora pozycji w stosie wywołań kolizji
        if (!this.isDead() && this.position == originalPosition) {
            this.position = nextPosition;
        }
    }

    // Zwraca identyfikator gatunkowy dla systemów renderowania grafiki i logów
    @Override
    public String draw() { return "Fox"; }

    // Implementacja metody fabrykującej potomka wywoływana przez funkcję breed()
    @Override
    protected Animal spawnChild(Position position) { return new Fox(position, world); }
}