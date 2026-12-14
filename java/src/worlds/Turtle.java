package worlds;

public class Turtle extends Animal {

    // Inicjalizacja instancji z nadpisanymi parametrami bazowymi: siła = 2, inicjatywa = 1
    public Turtle(Position position, World world) {
        super(position, world, 2, 1);
    }

    @Override
    public void action() {
        // Modyfikator częstotliwości ruchu: ewaluacja prawdopodobieństwa (25% szans na aktywację)
        if (rand.nextInt(4) == 0) {
            // Delegacja do standardowego algorytmu przemieszczania i kolizji z klasy bazowej Animal
            super.action();
        }
    }

    // Nadpisanie polimorficznego hooka defensywnego wywoływanego w cyklu kolizji napastnika
    @Override
    public boolean deflectsAttack(Organism attacker) {
        // Odrzucenie ataku (anulowanie kolizji) w przypadku napotkania encji o sile mniejszej niż 5
        return attacker.getStrength() < 5;
    }

    // Zwraca identyfikator gatunkowy niezbędny dla silnika renderowania GUI oraz systemu logów
    @Override
    public String draw() { return "Turtle"; }

    // Implementacja metody fabrykującej potomka wywoływana w procesie rozmnażania (metoda breed)
    @Override
    protected Animal spawnChild(Position position) { return new Turtle(position, world); }
}