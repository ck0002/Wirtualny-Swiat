package worlds;

import java.util.List;
import java.util.Random;

public abstract class Animal extends Organism {

    // Współdzielona instancja Random, dostępna dla klas pochodnych
    protected static final Random rand = new Random();

    public Animal(Position position, World world, int strength, int initiative) {
        super(position, world, strength, initiative);
    }

    @Override
    public void action() {
        // Pobranie listy sąsiadów z mapy
        List<Position> neighbors = world.getMap().getNeighbors(this.position);
        if (neighbors.isEmpty()) return;

        // Wyznaczenie pola docelowego i referencji do obiektu, który tam stoi
        Position nextPosition = neighbors.get(rand.nextInt(neighbors.size()));
        Organism other = world.getOrganismAt(nextPosition);

        // Bufor pozycji początkowej przed wywołaniem efektów kolizji
        Position originalPosition = this.position;

        // Inicjacja kolizji, jeśli docelowe pole jest zajęte przez żywy organizm
        if (other != null && other != this && !other.isDead()) {
            other.collision(this);
        }

        // Aktualizacja pozycji: wymaga przeżycia kolizji i braku przesunięć zewnętrznych (np. odrzucenia)
        if (!this.isDead() && this.position == originalPosition) {
            this.position = nextPosition;
        }
    }

    @Override
    public void collision(Organism attacker) {
        // Weryfikacja gatunku na podstawie nazwy: zgodne = rozmnażanie
        if (this.draw().equals(attacker.draw())) {
            this.breed();
            world.addLog(this.draw() + " i " + attacker.draw() + " rozmnażają się!");
        }
        // Gatunki niezgodne = walka
        else {
            // Weryfikacja hooków defensywnych/uników (nadpisywanych w klasach pochodnych)
            if (this.deflectsAttack(attacker)) {
                world.addLog(this.draw() + " odbija atak " + attacker.draw() + "!");
                return;
            }
            if (this.escapesFromFight()) {
                world.addLog(this.draw() + " ucieka przed walką z " + attacker.draw() + "!");
                return;
            }

            // Rozstrzygnięcie walki na podstawie siły (remis = wygrana napastnika)
            if (this.getStrength() > attacker.getStrength()) {
                world.addLog(this.draw() + " brutalnie pożera " + attacker.draw() + "!");
                attacker.die();
            } else {
                world.addLog(attacker.draw() + " brutalnie pożera " + this.draw() + "!");
                this.die();
            }
        }
    }

    // Domyślny hook polimorficzny wyłączający ucieczkę
    public boolean escapesFromFight() {
        return false;
    }

    protected void breed() {
        // Przeszukiwanie sąsiednich pól w celu znalezienia wolnego slotu na potomka
        List<Position> myNeighbors = world.getMap().getNeighbors(this.position);

        for (Position pos : myNeighbors) {
            if (world.getOrganismAt(pos) == null) {
                // Generowanie obiektu przez metodę fabrykującą i dodanie do świata
                Animal child = this.spawnChild(pos);
                if (child != null) {
                    world.addOrganism(child);
                }
                return;
            }
        }
    }

    // Metoda fabrykująca do implementacji w klasach konkretnych
    protected abstract Animal spawnChild(Position position);
}