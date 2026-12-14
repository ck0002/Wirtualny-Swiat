import tkinter as tk
from map_engine import SquareMap, HexMap, Position
from world import World
from gui import GameWindow
from organisms import Human, Wolf, Sheep, SosnowskysHogweed, CyberSheep


class StartupMenu:
    def __init__(self, root):
        self.root = root
        self.root.title("Konfiguracja Świata")
        self.root.geometry("300x200")
        self.root.eval('tk::PlaceWindow . center')  # Wyśrodkowanie okna na ekranie

        self.selected_map_class = None

        tk.Label(root, text="Wirtualny Świat", font=("Arial", 16, "bold")).pack(pady=10)
        tk.Label(root, text="Wybierz topologię mapy:").pack(pady=5)

        # Zmienna przechowująca wybór z Radiobuttonów
        self.map_var = tk.StringVar(value="Hex")

        tk.Radiobutton(root, text="Siatka Heksagonalna (HexMap)", variable=self.map_var, value="Hex").pack()
        tk.Radiobutton(root, text="Siatka Kwadratowa (SquareMap)", variable=self.map_var, value="Square").pack()

        tk.Button(root, text="Rozpocznij Grę", command=self.start_game, bg="green", fg="white",
                  font=("Arial", 10, "bold")).pack(pady=20)

    def start_game(self):
        if self.map_var.get() == "Hex":
            self.selected_map_class = HexMap
        else:
            self.selected_map_class = SquareMap

        self.root.quit()  # Zatrzymuje mainloop menu startowego


def main():
    # 1. Odpalenie Menu Startowego
    setup_root = tk.Tk()
    startup_menu = StartupMenu(setup_root)
    setup_root.mainloop()

    # Zabezpieczenie: jeśli gracz wyłączył okienko startowe "iksem", wychodzimy z programu
    if startup_menu.selected_map_class is None:
        return

    # Usuwamy okno startowe z pamięci, żeby zrobić miejsce dla głównej gry
    setup_root.destroy()

    # 2. Inicjalizacja Świata na podstawie wyboru
    map_width, map_height = 20, 20
    game_map = startup_menu.selected_map_class(map_width, map_height)
    world = World(game_map)

    # Wrzucenie początkowych zwierzaków na mapę
    world.add_organism(Human(Position(10, 10), world))
    world.add_organism(Wolf(Position(2, 2), world))
    world.add_organism(Sheep(Position(5, 5), world))
    world.add_organism(SosnowskysHogweed(Position(15, 15), world))
    world.add_organism(CyberSheep(Position(1, 15), world))

    # 3. Odpalenie właściwego okna gry
    game_root = tk.Tk()
    app = GameWindow(game_root, world)
    game_root.mainloop()


if __name__ == "__main__":
    main()