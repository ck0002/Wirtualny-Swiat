package worlds;

import javax.swing.*;
import java.awt.*;
import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;

public class BoardPanel extends JPanel {

    // Referencja do obiektu zarządzającego logiką symulacji
    private final World world;
    // Skalar definiujący rozmiar pojedynczej komórki siatki w pikselach
    private final int CELL_SIZE = 30;

    public BoardPanel(World world) {
        this.world = world;

        // Kalkulacja wymiarów obszaru roboczego
        // Uwzględnia dodatkowy offset na osi X (CELL_SIZE/2) wymagany dla siatki heksagonalnej
        int w = world.getMap().getWidth() * CELL_SIZE + (world.getMap() instanceof HexMap ? CELL_SIZE/2 : 0);
        int h = world.getMap().getHeight() * CELL_SIZE;
        this.setPreferredSize(new Dimension(w + 20, h + 20));

        // Podpięcie nasłuchiwania zdarzeń wejścia (mysz)
        this.addMouseListener(new MouseAdapter() {
            @Override
            public void mouseClicked(MouseEvent e) {
                // Transformacja współrzędnych ekranu (piksele) na współrzędne siatki logicznej
                int gridY = e.getY() / CELL_SIZE;

                // Kalkulacja przesunięcia (offsetu) dla nieparzystych wierszy w trybie HexMap
                int xOffset = (world.getMap() instanceof HexMap && gridY % 2 != 0) ? CELL_SIZE / 2 : 0;
                int gridX = (e.getX() - xOffset) / CELL_SIZE;

                // Wektor docelowy akcji
                Position clickedPos = new Position(gridX, gridY);

                // Weryfikacja granic mapy oraz dostępności komórki (brak innego organizmu)
                if (world.getMap().isPositionValid(clickedPos) && world.getOrganismAt(clickedPos) == null) {

                    // Tablica dostępnych typów dla interfejsu wyboru
                    String[] species = {"Wolf", "Sheep", "Fox", "Turtle", "Antelope", "CyberSheep",
                            "Grass", "SowThistle", "Guarana", "Belladonna", "Hogweed"};

                    // Wywołanie modalnego okna dialogowego Swing
                    String choice = (String) JOptionPane.showInputDialog(null, "Dodaj:", "Kreator",
                            JOptionPane.QUESTION_MESSAGE, null, species, species[0]);

                    // Walidacja wyboru i delegacja instancjonowania do metody fabrykującej
                    if (choice != null) {
                        Organism newOrg = world.spawnOrganism(choice, clickedPos);
                        if (newOrg != null) {
                            world.addOrganism(newOrg);
                            repaint(); // Wymuszenie wywołania paintComponent() w celu odświeżenia widoku
                        }
                    }
                }
            }
        });
    }

    // Nadpisanie metody renderującej komponentu Swing
    @Override
    protected void paintComponent(Graphics g) {
        super.paintComponent(g);
        Graphics2D g2 = (Graphics2D) g;

        // Włączenie algorytmu antyaliasingu w celu wygładzenia krawędzi (kluczowe dla heksagonów)
        g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

        // Iteracja po dwuwymiarowej tablicy przestrzeni mapy
        for (int y = 0; y < world.getMap().getHeight(); y++) {
            for (int x = 0; x < world.getMap().getWidth(); x++) {

                // Bazowe współrzędne rysowania kafelka
                int xPos = x * CELL_SIZE;
                int yPos = y * CELL_SIZE;

                // Aplikacja wektora przesunięcia osi X dla nieparzystych wierszy architektury heksagonalnej
                if (world.getMap() instanceof HexMap && y % 2 != 0) {
                    xPos += CELL_SIZE / 2;
                }

                // Pobranie referencji obiektu zajmującego daną komórkę
                Organism org = world.getOrganismAt(new Position(x, y));

                // Routing renderowania zależy od polimorficznego typu mapy
                if (world.getMap() instanceof HexMap) {
                    drawHex(g2, xPos, yPos, org);
                } else {
                    drawSquare(g2, xPos, yPos, org);
                }
            }
        }
    }

    // Renderowanie standardowej komórki ortogonalnej
    private void drawSquare(Graphics2D g2, int x, int y, Organism org) {
        // Wypełnienie tła
        g2.setColor(org != null ? getColorForOrganism(org) : Color.WHITE);
        g2.fillRect(x, y, CELL_SIZE, CELL_SIZE);

        // Rysowanie obramowania
        g2.setColor(Color.BLACK);
        g2.drawRect(x, y, CELL_SIZE, CELL_SIZE);
    }

    // Renderowanie komórki heksagonalnej
    private void drawHex(Graphics2D g2, int x, int y, Organism org) {
        // Definicja wierzchołków wielokąta (aproksymacja heksagonu) wpisanego w granice komórki
        int[] px = {x + CELL_SIZE/2, x + CELL_SIZE, x + CELL_SIZE, x + CELL_SIZE/2, x, x};
        int[] py = {y, y + CELL_SIZE/4, y + 3*CELL_SIZE/4, y + CELL_SIZE, y + 3*CELL_SIZE/4, y + CELL_SIZE/4};

        Polygon p = new Polygon(px, py, 6);

        // Wypełnienie tła
        g2.setColor(org != null ? getColorForOrganism(org) : Color.WHITE);
        g2.fillPolygon(p);

        // Rysowanie obramowania
        g2.setColor(Color.BLACK);
        g2.drawPolygon(p);
    }

    // Funkcja mapująca identyfikatory tekstowe na obiekty java.awt.Color
    private Color getColorForOrganism(Organism org) {
        switch (org.draw()) {
            case "Human": return Color.BLUE;
            case "Wolf": return Color.DARK_GRAY;
            case "Sheep": return Color.LIGHT_GRAY;
            case "Fox": return Color.ORANGE;
            case "Turtle": return new Color(0, 100, 0);
            case "Antelope": return new Color(139, 69, 19);
            case "CyberSheep": return Color.CYAN;
            case "Grass": return Color.GREEN;
            case "SowThistle": return Color.YELLOW;
            case "Guarana": return Color.RED;
            case "Belladonna": return new Color(128, 0, 128);
            case "Hogweed": return Color.MAGENTA;
            default: return Color.BLACK; // Zabezpieczenie (fallback) na wypadek nierozpoznanego typu
        }
    }
}