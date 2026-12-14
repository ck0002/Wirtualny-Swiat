package worlds;

import java.util.List;

public class SosnowskysHogweed extends Plant {

    // Inicjalizacja instancji z siłą bazową = 10
    public SosnowskysHogweed(Position position, World world) {
        super(position, world, 10);
    }

    @Override
    public void action() {
        // Faza 1: Skanowanie węzłów przyległych (obszar rażenia)
        List<Position> neighbors = world.getMap().getNeighbors(this.position);
        for (Position pos : neighbors) {
            Organism org = world.getOrganismAt(pos);

            // Identyfikacja celu: encja dziedzicząca po Animal
            if (org != null && org instanceof Animal) {
                // Wyjątek systemowy: weryfikacja identyfikatora gatunkowego "CyberSheep" (odporność)
                if (!org.draw().equals("CyberSheep")) {
                    // Rejestracja zdarzenia w logach i wywołanie flagi śmierci na celu
                    world.addLog(this.draw() + " toksycznie parzy i uśmierca " + org.draw() + "!");
                    org.die();
                }
            }
        }

        // Faza 2: Delegacja do algorytmu rozsiewania z klasy bazowej Plant
        super.action();
    }

    @Override
    public void collision(Organism attacker) {
        // Ewaluacja śmiertelności ataku na podstawie identyfikatora napastnika
        if (!attacker.draw().equals("CyberSheep")) {
            world.addLog(attacker.draw() + " zjada " + this.draw() + " i umiera w męczarniach!");
            attacker.die();
        } else {
            // Alternatywna ścieżka dla napastnika z systemową odpornością
            world.addLog(attacker.draw() + " bezlitośnie niszczy i zjada " + this.draw() + "!");
        }
        // Bezwzględna destrukcja instancji rośliny w wyniku kolizji
        this.die();
    }

    // Zwraca kluczowy identyfikator używany przez algorytmy szukające (np. findNearestHogweed w CyberSheep)
    @Override
    public String draw() { return "Hogweed"; }

    // Implementacja metody fabrykującej wywoływanej w procesie rozsiewania
    @Override
    protected Plant spawnChild(Position position) { return new SosnowskysHogweed(position, world); }
}