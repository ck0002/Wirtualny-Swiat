package worlds;

import java.util.ArrayList;
import java.util.List;

public class SquareMap implements WorldMap {

    // Niezmienne granice macierzy przestrzennej
    private final int width;
    private final int height;

    // Inicjalizacja wymiarów mapy
    public SquareMap(int width, int height){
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

    // Algorytm wyznaczania węzłów przyległych dla topologii kwadratowej (Sąsiedztwo Moore'a - 8 kierunków)
    @Override
    public List<Position> getNeighbors(Position position) {
        List<Position> neighbors = new ArrayList<>();

        // Iteracja po macierzy przesunięć lokalnych [-1, 1] dla osi X i Y
        for (int dx = -1; dx <= 1 ; dx++) {
            for(int dy = -1; dy <= 1; dy++) {

                // Filtrowanie wektora zerowego (bieżąca pozycja encji)
                if (dx == 0 && dy == 0) continue;

                // Generowanie wektora sąsiada
                Position neighbor = new Position(position.x + dx, position.y + dy);

                // Weryfikacja brzegowa przed agregacją w liście wynikowej
                if(isPositionValid(neighbor)){
                    neighbors.add(neighbor);
                }
            }
        }
        return neighbors;
    }
}