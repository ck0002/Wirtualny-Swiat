package worlds;

public class SowThistle extends Plant {

    // Inicjalizacja instancji z siłą bazową równą 0
    public SowThistle(Position position, World world) {
        super(position, world, 0);
    }

    @Override
    public void action() {
        // Nadpisanie domyślnego cyklu: pętla wymuszająca 3 niezależne próby rozsiania w ramach jednej tury
        for (int i = 0; i < 3; i++) {

            // Ewaluacja prawdopodobieństwa (10%) dla każdej iteracji z wykorzystaniem
            // chronionego generatora (RNG) odziedziczonego z klasy bazowej Plant
            if (rand.nextInt(10) == 0) {
                spread();
            }
        }
    }

    // Zwraca identyfikator gatunkowy niezbędny dla silnika renderowania GUI oraz systemu logów
    @Override
    public String draw() { return "SowThistle"; }

    // Implementacja metody fabrykującej potomka wywoływana w procesie rozsiewania (metoda spread)
    @Override
    protected Plant spawnChild(Position position) { return new SowThistle(position, world); }
}