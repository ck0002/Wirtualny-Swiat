package worlds;

import java.util.Objects;

public class Position {

    // Niezmienne (immutable) składowe wektora przestrzennego.
    // Użycie słowa kluczowego 'final' zabezpiecza przed modyfikacją stanu po inicjalizacji.
    public final int x;
    public final int y;

    public Position(int x, int y) {
        this.x = x;
        this.y = y;
    }

    // Nadpisanie kontraktu equals() w celu porównywania logicznego (wartości współrzędnych),
    // a nie porównywania adresów referencyjnych w pamięci.
    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Position position = (Position) o;
        return x == position.x && y == position.y;
    }

    // Nadpisanie kontraktu hashCode() – bezwzględnie wymagane przy nadpisaniu equals().
    // Gwarantuje poprawne zarządzanie kolizjami w strukturach danych opartych na tablicach z hashowaniem.
    @Override
    public int hashCode() {
        return Objects.hash(x, y);
    }
}