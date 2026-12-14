package worlds;

import java.util.ArrayList;
import java.util.List;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;

public class World {
    // Kolekcje i zmienne przechowujące stan maszyny wirtualnego świata
    private final WorldMap map;
    private final List<Organism> organisms;
    private int turn;
    private List<String> eventLogs = new ArrayList<>();

    // Inicjalizacja instancji świata
    public World(WorldMap map){
        this.map = map;
        this.turn = 0;
        this.organisms = new ArrayList<>();
    }

    // Akcesory stanu
    public WorldMap getMap() {
        return map;
    }

    public int getTurn() {
        return turn;
    }

    public void addOrganism(Organism organism) {
        organisms.add(organism);
    }

    public List<Organism> getOrganisms() {
        return organisms;
    }
    // ==========================================================
    // FABRYKA ORGANIZMÓW (Mapowanie instancji po typie string)
    // ==========================================================

    public Organism spawnOrganism(String type, Position pos) {
        switch (type) {
            case "Wolf": return new Wolf(pos, this);
            case "Sheep": return new Sheep(pos, this);
            case "Fox": return new Fox(pos, this);
            case "Turtle": return new Turtle(pos, this);
            case "Antelope": return new Antelope(pos, this);
            case "CyberSheep": return new CyberSheep(pos, this);
            case "Human": return new Human(pos, this);

            case "Grass": return new Grass(pos, this);
            case "SowThistle": return new SowThistle(pos, this);
            case "Guarana": return new Guarana(pos, this);
            case "Belladonna": return new Belladonna(pos, this);
            case "Hogweed": return new SosnowskysHogweed(pos, this);

            default: return null;
        }
    }

    // ==========================================================
    // GŁÓWNA PĘTLA SILNIKA TUROWEGO
    // ==========================================================
    public void takeTurn() {
        turn++;
        clearLogs();
        addLog("--- Rozpoczęto turę " + turn + " ---");

        // 1. Sortowanie list obiektów (Priorytet wywołania: inicjatywa -> wiek, malejąco)
        organisms.sort((o1, o2) -> {
            if (o1.getInitiative() != o2.getInitiative()) {
                return Integer.compare(o2.getInitiative(), o1.getInitiative());
            } else {
                return Integer.compare(o2.getAge(), o1.getAge());
            }
        });

        // 2. Izolacja stanu poprzez stworzenie kopii na bieżącą turę (zabezpieczenie przed noworodkami)
        List<Organism> currentTurnOrganisms = new ArrayList<>(organisms);

        // 3. Iteracja i wykonanie akcji (z walidacją przeżywalności instancji wewnątrz samej tury)
        for (Organism org : currentTurnOrganisms) {
            if (!org.isDead() && organisms.contains(org)) {
                org.action();
                org.growOlder();
            }
        }

        // 4. Garbage Collection (usuwanie wszystkich encji oflagowanych jako zniszczone)
        organisms.removeIf(Organism::isDead);
    }

    // ==========================================================
    // METODY WYSZUKUJĄCE OBIEKTY
    // ==========================================================

    // Skanuje kolekcję w poszukiwaniu obiektu zajmującego wskazany wektor
    public Organism getOrganismAt(Position position) {
        for (Organism org : organisms) {
            if (org.getPosition().equals(position) && !org.isDead()) {
                return org;
            }
        }
        return null;
    }

    // Wyszukuje instancję po typie klasy (instanceof) do parsowania zdarzeń gracza
    public Human getHuman() {
        for (Organism org : organisms) {
            if (org instanceof Human && !org.isDead()) {
                return (Human) org;
            }
        }
        return null;
    }

    // ==========================================================
    // SYSTEM LOGOWANIA ZDARZEŃ Z TURY
    // ==========================================================

    public void addLog(String message) {
        eventLogs.add(message);
    }

    public List<String> getEventLogs() {
        return eventLogs;
    }

    public void clearLogs() {
        eventLogs.clear();
    }
    // ==========================================================
    // ZAPIS I ODCZYT STANU GRY (Moduł I/O Serializacji)
    // ==========================================================

    public void saveToFile(String fileName) {
        try (PrintWriter out = new PrintWriter(fileName)) {
            // Zapis nagłówka macierzy i licznika tury
            out.println(map.getWidth() + " " + map.getHeight() + " " + turn);

            // Zrzut właściwości obiektów do strumienia wejściowego
            for (Organism org : organisms) {
                if (!org.isDead()) {
                    String baseStats = org.draw() + " " +
                            org.getPosition().x + " " +
                            org.getPosition().y + " " +
                            org.getStrength() + " " +
                            org.getInitiative() + " " +
                            org.getAge();

                    // Instrukcja warunkowa poszerzająca serializację dla stanu parametrów klasy Human
                    if (org.draw().equals("Human")) {
                        Human h = (Human) org;
                        out.println(baseStats + " " + h.getAbilityActiveTimer() + " " + h.getAbilityCooldown());
                    } else {
                        out.println(baseStats);
                    }
                }
            }
            System.out.println("Gra zostala zapisana do pliku: " + fileName);
        } catch (FileNotFoundException e) {
            System.out.println("Blad podczas zapisywania pliku!");
        }
    }

    public void loadFromFile(String fileName) {
        try (Scanner scanner = new Scanner(new File(fileName))) {
            organisms.clear(); // Opróżnienie bufora mapy dla wczytywanych danych

            // Inicjalizacja metadanych z nagłówka pliku
            int w = scanner.nextInt();
            int h = scanner.nextInt();
            this.turn = scanner.nextInt();

            // Pętla dekodująca wpisy do odtworzenia pełnej struktury zrzuconych instancji
            while (scanner.hasNext()) {
                String type = scanner.next();
                int x = scanner.nextInt();
                int y = scanner.nextInt();
                int strength = scanner.nextInt();
                int initiative = scanner.nextInt();
                int age = scanner.nextInt();

                Position pos = new Position(x, y);
                Organism newOrg = spawnOrganism(type, pos);

                if (newOrg != null) {
                    newOrg.setStrength(strength);

                    // Inkrementacja wektora wieku
                    for (int i = 0; i < age; i++) {
                        newOrg.growOlder();
                    }

                    // Poszerzona deserializacja dla instancji dziedziczących specjalne właściwości (Human)
                    if (type.equals("Human")) {
                        int activeTimer = scanner.nextInt();
                        int cooldown = scanner.nextInt();
                        Human h_load = (Human) newOrg;
                        h_load.setAbilityActiveTimer(activeTimer);
                        h_load.setAbilityCooldown(cooldown);
                    }

                    organisms.add(newOrg);
                }
            }
            System.out.println("Gra zostala wczytana z pliku: " + fileName);
        } catch (FileNotFoundException e) {
            System.out.println("Nie znaleziono pliku zapisu!");
        }
    }
    // Zwraca referencję do Człowieka (jeśli żyje)
}