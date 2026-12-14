package worlds;

import java.util.List;
import java.util.Random;

public abstract class Plant extends Organism {

    // Współdzielony generator liczb losowych do ewaluacji prawdopodobieństwa (RNG)
    protected static final Random rand = new Random();

    // Inicjalizacja instancji z wymuszonym parametrem inicjatywy równym 0 (zgodnie ze specyfikacją roślin)
    public Plant(Position position, World world, int strength) {
        super(position, world, strength, 0);
    }

    @Override
    public void action() {
        // Ewaluacja mechaniki rozsiewania opartej na dystrybucji prawdopodobieństwa (szansa sukcesu: 10%)
        if (rand.nextInt(10) == 0) {
            spread();
        }
    }

    @Override
    public void collision(Organism attacker) {
        // Rejestracja w strumieniu logów i wywołanie flagi śmierci (konsumpcja instancji przez napastnika)
        world.addLog(attacker.draw() + " ze smakiem zjada " + this.draw() + "!");
        this.die();
    }

    // Algorytm ekspansji przestrzennej (rozsiewanie na węzły przyległe)
    protected void spread() {
        List<Position> neighbors = world.getMap().getNeighbors(this.position);
        if (neighbors.isEmpty()) return;

        // Wyznaczenie docelowego węzła na podstawie losowej selekcji z puli sąsiadów
        Position target = neighbors.get(rand.nextInt(neighbors.size()));

        // Weryfikacja dostępności węzła i wywołanie procedury instancjonowania potomka
        if (world.getOrganismAt(target) == null) {
            Plant child = this.spawnChild(target);
            if (child != null) {
                world.addOrganism(child);
            }
        }
    }

    // Sygnatura metody fabrykującej narzucająca implementację w klasach pochodnych
    protected abstract Plant spawnChild(Position position);
}