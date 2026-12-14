package worlds;

public class Belladonna extends Plant {

    // Inicjalizacja z nadpisaną siłą bazową (99 - wartość symboliczna,
    // faktyczna mechanika uśmiercania wymuszona jest bezpośrednio w metodzie collision)
    public Belladonna(Position position, World world) {
        super(position, world, 99);
    }

    @Override
    public void collision(Organism attacker) {
        // Natychmiastowe wywołanie flagi śmierci na obiekcie napastnika (omija weryfikację siły)
        attacker.die();

        // Destrukcja instancji rośliny (usunięcie z planszy w wyniku interakcji)
        this.die();
    }

    // Identyfikator klasy wykorzystywany przez interfejs graficzny oraz strumień logów
    @Override
    public String draw() { return "Belladonna"; }

    // Implementacja metody fabrykującej potomka wykorzystywana przez algorytm rozsiewania
    @Override
    protected Plant spawnChild(Position position) { return new Belladonna(position, world); }
}