package worlds;

import java.util.List;

public class CyberSheep extends Animal {

    // Inicjalizacja z nadpisanymi statystykami bazowymi: siła = 11, inicjatywa = 4
    public CyberSheep(Position position, World world) {
        super(position, world, 11, 4);
    }

    // Identyfikator klasy. Stanowi klucz weryfikujący odporność w metodach klasy SosnowskysHogweed
    @Override
    public String draw() {
        return "CyberSheep";
    }

    @Override
    public void action() {
        // Próba akwizycji celu (najbliższy obiekt Hogweed) w przestrzeni mapy
        Position hogweedTarget = findNearestHogweed();

        if (hogweedTarget == null) {
            // Brak celu: fallback do domyślnego algorytmu losowego ruchu z klasy Animal
            super.action();
        } else {
            // Cel namierzony: wywołanie dedykowanego algorytmu śledzącego
            moveToTarget(hogweedTarget);
        }
    }

    // Implementacja metody fabrykującej potomka
    @Override
    protected Animal spawnChild(Position position) {
        return new CyberSheep(position, world);
    }

    // ==========================================================
    // LOGIKA CYBERNETYCZNA (ALGORYTMY SZUKAJĄCE)
    // ==========================================================

    // Skanowanie globalnej listy organizmów w poszukiwaniu najbliższego aktywnego obiektu Hogweed
    private Position findNearestHogweed() {
        Position myPos = this.position;
        Position nearestPos = null;

        // Inicjalizacja bufora minimalnego dystansu maksymalną wartością zmiennoprzecinkową
        double minDistance = Double.MAX_VALUE;

        // Iteracja po wszystkich encjach zarejestrowanych w obiekcie World
        for (Organism org : world.getOrganisms()) {

            // Weryfikacja stanu żywotności oraz dopasowania wzorca string (typ Hogweed)
            if (!org.isDead() && org.draw().equals("Hogweed")) {

                // Obliczanie kwadratu odległości euklidesowej względem badanego celu
                // (optymalizacja wydajnościowa: pominięcie operacji pierwiastkowania Math.sqrt)
                double dist = Math.pow(myPos.x - org.getPosition().x, 2) +
                        Math.pow(myPos.y - org.getPosition().y, 2);

                // Aktualizacja wektora najbliższego celu w przypadku znalezienia mniejszej wartości
                if (dist < minDistance) {
                    minDistance = dist;
                    nearestPos = org.getPosition();
                }
            }
        }
        return nearestPos;
    }

    // Algorytm zachłanny wyznaczający wektor ruchu minimalizujący dystans do celu
    private void moveToTarget(Position targetPos) {
        // Pobranie listy bezpośrednio przylegających węzłów (sąsiadów)
        List<Position> neighbors = world.getMap().getNeighbors(this.position);
        if (neighbors.isEmpty()) return;

        Position bestMove = null;
        double minDistance = Double.MAX_VALUE;

        // Ewaluacja kwadratu odległości euklidesowej dla każdego sąsiada względem celu
        for (Position neighbor : neighbors) {
            double dist = Math.pow(neighbor.x - targetPos.x, 2) +
                    Math.pow(neighbor.y - targetPos.y, 2);

            if (dist < minDistance) {
                minDistance = dist;
                bestMove = neighbor;
            }
        }

        // Inicjacja standardowej sekwencji kolizji i weryfikacji ruchu dla wyznaczonego węzła
        if (bestMove != null) {
            Organism other = world.getOrganismAt(bestMove);

            // Bufor wektora pozycji przed zainicjowaniem kolizji
            Position originalPosition = this.position;

            if (other != null && other != this && !other.isDead()) {
                other.collision(this);
            }

            // Finalizacja ruchu: wymaga przeżycia instancji i braku modyfikacji pozycji w trakcie kolizji
            if (!this.isDead() && this.position == originalPosition) {
                this.position = bestMove;
            }
        }
    }
}