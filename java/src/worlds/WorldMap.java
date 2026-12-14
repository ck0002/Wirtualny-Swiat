package worlds;

import java.util.List;

// Interfejs definiujący kontrakt abstrakcyjny dla struktur reprezentujących topologię przestrzeni symulacji
public interface WorldMap {

    // Zwraca stałą skalarną definiującą szerokość macierzy (rozmiar osi X)
    int getWidth();

    // Zwraca stałą skalarną definiującą wysokość macierzy (rozmiar osi Y)
    int getHeight();

    // Walidacja brzegowa - weryfikuje, czy podany wektor przestrzenny znajduje się wewnątrz zadeklarowanych granic mapy
    boolean isPositionValid(Position position);

    // Zwraca kolekcję wektorów reprezentujących prawidłowe węzły przyległe (sąsiadów) w zależności od implementacji topologii mapy
    List<Position> getNeighbors(Position position);
}