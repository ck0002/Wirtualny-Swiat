package worlds;

public abstract class Organism {

    // Zmienne stanu chronione (protected) - dostępne w obrębie pakietu i dla klas dziedziczących
    protected int strength;
    protected int initiative;
    protected int age;
    protected Position position;
    protected World world;

    // Konstruktor bazowy inicjalizujący stan encji
    public Organism(Position position, World world, int strength, int initiative) {
        this.position = position;
        this.world = world;
        this.strength = strength;
        this.initiative = initiative;
        // Inicjalizacja wieku bazowego
        this.age = 0;
    }

    // ==========================================================
    // ABSTRAKCYJNY KONTRAKT POLIMORFICZNY
    // ==========================================================

    // Sygnatura metody ewaluującej logikę tury
    public abstract void action();

    // Sygnatura metody rozwiązującej konflikt przestrzenny
    public abstract void collision(Organism other);

    // Identyfikator zasobu dla systemów widoku
    public abstract String draw();

    // ==========================================================
    // POLIMORFICZNE HOOKI ZDARZEŃ (Event Hooks)
    // ==========================================================

    // Domyślny modyfikator obrony (nadpisywany m.in. przez obiekty Turtle i Human)
    public boolean deflectsAttack(Organism attacker) {
        return false;
    }

    // ==========================================================
    // AKCESORY I MUTATORY (Getters/Setters)
    // ==========================================================

    public int getStrength() { return strength; }
    public void setStrength(int strength) { this.strength = strength; }

    public int getInitiative() { return initiative; }

    public int getAge() { return age; }
    // Inkrementator cyklu życia wywoływany przez maszynę stanów World
    public void growOlder() { this.age++; }

    public Position getPosition() { return position; }
    public void setPosition(Position position) { this.position = position; }

    public World getWorld() { return world; }

    // Zarządzanie cyklem życia: optymalizacja flagi przeżywalności (wykorzystanie pola strength < 0)
    public boolean isDead() { return this.strength < 0; }
    public void die() { this.strength = -1; }

}