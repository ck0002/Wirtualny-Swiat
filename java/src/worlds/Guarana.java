package worlds;

public class Guarana extends Plant {

    // Inicjalizacja instancji z siłą bazową równą 0
    public Guarana(Position position, World world) {
        super(position, world, 0);
    }

    @Override
    public void collision(Organism attacker) {
        // Rejestracja interakcji w globalnym strumieniu logów
        world.addLog(attacker.draw() + " zjada " + this.draw() + " i zyskuje +3 do siły!");

        // Aplikacja trwałego modyfikatora (buffa) do bazowej statystyki siły napastnika
        attacker.setStrength(attacker.getStrength() + 3);

        // Destrukcja instancji rośliny po skonsumowaniu
        this.die();
    }

    // Zwraca identyfikator gatunkowy niezbędny dla silnika renderowania GUI oraz systemu logów
    @Override
    public String draw() { return "Guarana"; }

    // Implementacja metody fabrykującej potomka wywoływana w algorytmie rozsiewania (klasa Plant)
    @Override
    protected Plant spawnChild(Position position) { return new Guarana(position, world); }
}