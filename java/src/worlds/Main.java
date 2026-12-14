package worlds;

import javax.swing.*;

public class Main {
    public static void main(String[] args) {
        // 1. Wybór rodzaju mapy
        String[] mapTypes = {"Kwadratowa", "Heksagonalna"};
        int mapChoice = JOptionPane.showOptionDialog(null, "Wybierz rodzaj mapy:", "Nowa Gra",
                JOptionPane.DEFAULT_OPTION, JOptionPane.QUESTION_MESSAGE, null, mapTypes, mapTypes[0]);

        if (mapChoice == -1) return; // Zamknięto okno

        // 2. Wybór rozmiaru
        int width = Integer.parseInt(JOptionPane.showInputDialog("Podaj szerokość mapy:", "20"));
        int height = Integer.parseInt(JOptionPane.showInputDialog("Podaj wysokość mapy:", "20"));

        // 3. Tworzenie odpowiedniej mapy
        WorldMap map;
        if (mapChoice == 0) {
            map = new SquareMap(width, height);
        } else {
            map = new HexMap(width, height);
        }

        World world = new World(map);

        // 4. Dodajemy początkowe organizmy
        world.addOrganism(new Human(new Position(width/2, height/2), world));
        world.addOrganism(new Wolf(new Position(1, 1), world));
        world.addOrganism(new Sheep(new Position(width-2, height-2), world));

        // 5. Start GUI
        javax.swing.SwingUtilities.invokeLater(() -> {
            new GameWindow(world);
        });
    }
}