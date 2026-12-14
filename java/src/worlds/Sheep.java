package worlds;

public class Sheep extends Animal {

    // Inicjalizacja instancji z domyślnymi parametrami dla gatunku: siła = 4, inicjatywa = 4
    public Sheep(Position position, World world) {
        super(position, world, 4, 4);
    }

    // Zwraca identyfikator klasy wykorzystywany przez system renderowania oraz strumień logów
    @Override
    public String draw() {
        return "Sheep";
    }

    // Implementacja polimorficznej metody fabrykującej wywoływanej w procesie rozmnażania (metoda breed)
    @Override
    protected Animal spawnChild(Position position) {
        return new Sheep(position, this.world);
    }
}