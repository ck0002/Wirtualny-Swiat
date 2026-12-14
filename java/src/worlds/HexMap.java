package worlds;

import java.util.ArrayList;
import java.util.List;

public class HexMap implements WorldMap {

    // Niezmienne granice macierzy przestrzennej
    private final int width;
    private final int height;

    // Inicjalizacja wymiarów mapy
    public HexMap(int width, int height){
        this.height = height;
        this.width = width;
    }

    // Akcesory wymiarów
    @Override
    public int getWidth(){
        return width;
    }

    @Override
    public int getHeight(){
        return height;
    }

    // Walidacja brzegowa wektora pozycji w czasie stałym O(1)
    @Override
    public boolean isPositionValid(Position position) {
        return position.x >= 0 && position.x < width && position.y >= 0 && position.y < height;
    }

    // Algorytm wyznaczania węzłów przyległych dla topologii heksagonalnej
    // (wariant: pointy-topped, offset coordinates)
    @Override
    public List<Position> getNeighbors(Position position) {
        List<Position> neighbors = new ArrayList<>();
        int x = position.x;
        int y = position.y;

        // 1. Wektory ruchu w osi X (niezależne od przesunięcia wiersza)
        addIfValid(neighbors, new Position(x - 1, y));
        addIfValid(neighbors, new Position(x + 1, y));

        // 2. Wektory ruchu ukośnego (kompensacja przesunięcia zależna od parzystości wiersza Y)
        if (y % 2 == 0) {
            // Przesunięcia dla wierszy parzystych (0, 2, 4...)
            addIfValid(neighbors, new Position(x, y - 1));
            addIfValid(neighbors, new Position(x + 1, y - 1));
            addIfValid(neighbors, new Position(x, y + 1));
            addIfValid(neighbors, new Position(x + 1, y + 1));
        } else {
            // Przesunięcia dla wierszy nieparzystych (1, 3, 5...)
            addIfValid(neighbors, new Position(x - 1, y - 1));
            addIfValid(neighbors, new Position(x, y - 1));
            addIfValid(neighbors, new Position(x - 1, y + 1));
            addIfValid(neighbors, new Position(x, y + 1));
        }

        return neighbors;
    }

    // Funkcja pomocnicza chroniąca listę wynikową przed wstrzyknięciem węzłów spoza zakresu mapy
    private void addIfValid(List<Position> list, Position pos) {
        if (isPositionValid(pos)) {
            list.add(pos);
        }
    }
}