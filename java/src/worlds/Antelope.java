package worlds;

import java.util.List;

public class Antelope extends Animal {

    // Inicjalizacja z nadpisanymi statystykami: siła = 4, inicjatywa = 4
    public Antelope(Position position, World world) {
        super(position, world, 4, 4);
    }

    @Override
    public void action() {
        // KROK 1: Pobranie sąsiadów dla pierwszej fazy ruchu
        List<Position> firstStep = world.getMap().getNeighbors(this.position);
        if (firstStep.isEmpty()) return;

        // Wyznaczenie pola pośredniego
        Position middlePos = firstStep.get(rand.nextInt(firstStep.size()));

        // KROK 2: Pobranie sąsiadów pola pośredniego w celu symulacji ruchu o zasięgu 2
        List<Position> secondStep = world.getMap().getNeighbors(middlePos);
        if (secondStep.isEmpty()) return;

        // Wyznaczenie ostatecznego pola docelowego
        Position finalPosition = secondStep.get(rand.nextInt(secondStep.size()));

        Organism other = world.getOrganismAt(finalPosition);

        // Bufor pozycji początkowej do weryfikacji po kolizji
        Position originalPosition = this.position;

        // Inicjacja kolizji z obiektem na polu docelowym
        if (other != null && other != this && !other.isDead()) {
            other.collision(this);
        }

        // Aktualizacja pozycji: weryfikacja przeżycia kolizji i braku modyfikacji pozycji przez inne metody
        if (!this.isDead() && this.position == originalPosition) {
            this.position = finalPosition;
        }
    }

    @Override
    public boolean escapesFromFight() {
        // Implementacja mechaniki uniku: 50% szans (pula {0, 1})
        if (rand.nextInt(2) == 0) {

            // Przeszukiwanie węzłów sąsiadujących w poszukiwaniu pustego pola
            List<Position> neighbors = world.getMap().getNeighbors(this.position);
            for (Position pos : neighbors) {
                if (world.getOrganismAt(pos) == null) {
                    // Modyfikacja wektora pozycji i zwrócenie flagi udanej ucieczki
                    this.position = pos;
                    return true;
                }
            }
        }
        // Fallback: nieudane losowanie lub brak wolnych pól wokół
        return false;
    }

    // Identyfikator obiektu w GUI i logach
    @Override
    public String draw() { return "Antelope"; }

    // Implementacja metody fabrykującej potomka
    @Override
    protected Animal spawnChild(Position position) { return new Antelope(position, world); }
}