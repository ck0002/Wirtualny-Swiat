package worlds;

public class Grass extends Plant {

    // Inicjalizacja instancji z siłą bazową równą 0
    // (mechaniki takie jak rozsiewanie czy bycie zjedzonym są całkowicie dziedziczone z klasy Plant)
    public Grass(Position position, World world) {
        super(position, world, 0);
    }

    // Zwraca identyfikator gatunkowy niezbędny dla silnika renderowania GUI oraz systemu logów
    @Override
    public String draw() { return "Grass"; }

    // Implementacja metody fabrykującej potomka wywoływana w procesie rozsiewania (metoda action z klasy Plant)
    @Override
    protected Plant spawnChild(Position position) { return new Grass(position, world); }
}