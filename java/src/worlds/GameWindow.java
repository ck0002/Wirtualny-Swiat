package worlds;

import javax.swing.*;
import java.awt.*;
import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;

public class GameWindow extends JFrame {

    // Zależności do logiki biznesowej i dedykowanego panelu renderowania
    private final World world;
    private final BoardPanel boardPanel;

    // Referencje do komponentów GUI wymagających dynamicznej aktualizacji stanu (HUD)
    private JLabel turnLabel;
    private JLabel abilityLabel;
    private JTextArea logArea;

    public GameWindow(World world) {
        this.world = world;

        // Konfiguracja głównego kontenera JFrame i jego menedżera układu
        this.setTitle("Wirtualny Świat - Symulator");
        this.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        this.setLayout(new BorderLayout());

        // --- PANEL PÓŁNOCNY: HUD (Metadane i status) ---
        JPanel topPanel = new JPanel();
        topPanel.setLayout(new FlowLayout(FlowLayout.CENTER, 30, 10));

        // Inicjalizacja etykiety z danymi autora
        JLabel studentInfo = new JLabel("Cyprian Księżopolski, Indeks: 208132");
        studentInfo.setFont(new Font("Arial", Font.ITALIC, 14));

        turnLabel = new JLabel("Tura: " + world.getTurn());
        turnLabel.setFont(new Font("Arial", Font.BOLD, 16));

        abilityLabel = new JLabel("Tarcza Alzura: Gotowa");
        abilityLabel.setFont(new Font("Arial", Font.BOLD, 16));
        abilityLabel.setForeground(Color.BLUE);

        topPanel.add(studentInfo);
        topPanel.add(turnLabel);
        topPanel.add(abilityLabel);
        this.add(topPanel, BorderLayout.NORTH);

        // --- PANEL CENTRALNY: Przestrzeń renderowania mapy ---
        boardPanel = new BoardPanel(world);
        // Wykorzystanie GridBagLayout do zachowania proporcji i automatycznego wyśrodkowania widoku
        JPanel centerPanel = new JPanel(new GridBagLayout());
        centerPanel.add(boardPanel);
        this.add(centerPanel, BorderLayout.CENTER);

        // --- PANEL WSCHODNI: Strumień logów zdarzeń ---
        // Konfiguracja obszaru tekstowego (tylko do odczytu) ze zintegrowanym paskiem przewijania
        logArea = new JTextArea(20, 30);
        logArea.setEditable(false);
        logArea.setFont(new Font("Monospaced", Font.PLAIN, 12));
        JScrollPane scrollPane = new JScrollPane(logArea);
        scrollPane.setBorder(BorderFactory.createTitledBorder("Dziennik Zdarzeń"));
        this.add(scrollPane, BorderLayout.EAST);

        // --- PANEL POŁUDNIOWY: Kontrolery stanu gry ---
        JPanel buttonPanel = new JPanel();
        JButton nextTurnButton = new JButton("Następna Tura");
        JButton saveButton = new JButton("Zapisz");
        JButton loadButton = new JButton("Wczytaj");

        // Rejestracja listenerów zdarzeń dla przycisków interfejsu
        nextTurnButton.addActionListener(e -> {
            world.takeTurn();
            updateGUI();
            this.requestFocus(); // Krytyczne: przywrócenie fokusu do okna dla nasłuchu klawiatury
        });

        saveButton.addActionListener(e -> {
            world.saveToFile("savegame.txt");
            JOptionPane.showMessageDialog(this, "Gra zapisana!");
            this.requestFocus();
        });

        loadButton.addActionListener(e -> {
            world.loadFromFile("savegame.txt");
            updateGUI();
            JOptionPane.showMessageDialog(this, "Gra wczytana!");
            this.requestFocus();
        });

        buttonPanel.add(nextTurnButton);
        buttonPanel.add(saveButton);
        buttonPanel.add(loadButton);
        this.add(buttonPanel, BorderLayout.SOUTH);

        // --- KONTROLER WEJŚCIA: Nasłuchiwanie zdarzeń klawiatury ---
        this.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                Human human = world.getHuman();
                boolean arrowPressed = false;

                // Walidacja instancji gracza i mapowanie kodów klawiszy na wektory ruchu
                if (human != null) {
                    Position pos = human.getPosition();
                    switch (e.getKeyCode()) {
                        case KeyEvent.VK_UP:
                            human.setNextMove(new Position(pos.x, pos.y - 1));
                            arrowPressed = true;
                            break;
                        case KeyEvent.VK_DOWN:
                            human.setNextMove(new Position(pos.x, pos.y + 1));
                            arrowPressed = true;
                            break;
                        case KeyEvent.VK_LEFT:
                            human.setNextMove(new Position(pos.x - 1, pos.y));
                            arrowPressed = true;
                            break;
                        case KeyEvent.VK_RIGHT:
                            human.setNextMove(new Position(pos.x + 1, pos.y));
                            arrowPressed = true;
                            break;
                        case KeyEvent.VK_T:
                            human.activateAbility();
                            updateGUI(); // Asynchroniczna aktualizacja HUD bez inkrementacji tury
                            break;
                    }
                }

                // Automatyczne wyzwolenie mechaniki turowej w przypadku wykrycia zmiany wektora ruchu
                if (arrowPressed) {
                    world.takeTurn();
                    updateGUI();
                }
            }
        });

        // Finalizacja renderowania okna głównego
        this.pack();
        this.setLocationRelativeTo(null);
        this.setFocusable(true); // Umożliwia przechwytywanie zdarzeń przez KeyListener
        this.setVisible(true);
        updateGUI();
    }

    // ==========================================
    // METODY AKTUALIZUJĄCE WIDOK
    // ==========================================

    // Synchronizacja stanu widoku (GUI) z aktualnym stanem logiki biznesowej (World/Human)
    private void updateGUI() {
        // Aktualizacja licznika globalnego
        turnLabel.setText("Tura: " + world.getTurn());

        Human human = world.getHuman();

        // Ewaluacja stanów umiejętności i aktualizacja UI (kolorystyka i etykiety)
        if (human != null) {
            if (human.getAbilityActiveTimer() > 0) {
                abilityLabel.setText("Tarcza Alzura: Aktywna (" + human.getAbilityActiveTimer() + " tur)");
                abilityLabel.setForeground(new Color(0, 150, 0));
            } else if (human.getAbilityCooldown() > 0) {
                abilityLabel.setText("Tarcza Alzura: Cooldown (" + human.getAbilityCooldown() + " tur)");
                abilityLabel.setForeground(Color.RED);
            } else {
                abilityLabel.setText("Tarcza Alzura: Gotowa");
                abilityLabel.setForeground(Color.BLUE);
            }
        } else {
            abilityLabel.setText("Człowiek nie żyje!");
            abilityLabel.setForeground(Color.BLACK);
        }

        // Odbudowa strumienia tekstowego w panelu logów (czyszczenie i iteracyjna rekonstrukcja)
        logArea.setText("");
        for (String log : world.getEventLogs()) {
            logArea.append(log + "\n");
        }

        // Delegacja żądania przerysowania (repaint) na wątek AWT-EventQueue dla panelu mapy
        boardPanel.repaint();
    }
}