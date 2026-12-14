package worlds;

public class Wolf extends Animal {

    // Inicjalizacja instancji z domyślnymi parametrami dla gatunku: siła = 9, inicjatywa = 5
    public Wolf(Position position, World world) {
        super(position, world, 9, 5);
    }

    // Zwraca identyfikator gatunkowy niezbędny dla silnika renderowania GUI oraz systemu logów
    @Override
    public String draw() {
        return "Wolf";
    }

    // Implementacja polimorficznej metody fabrykującej wywoływanej w procesie rozmnażania (metoda breed)
    @Override
    protected Animal spawnChild(Position position) {
        return new Wolf(position, this.world);
    }
}