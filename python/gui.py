import tkinter as tk
from tkinter import messagebox, ttk
from world import World
from map_engine import Position, HexMap
import organisms

COLORS = {
    "Human": "blue",
    "Wolf": "black",            # Wyraźny czarny drapieżnik
    "Sheep": "white",           # Biała ofiara (widoczna dzięki czarnym konturom)
    "Fox": "orange",
    "Turtle": "olive",          # Oliwkowy pancerz
    "Antelope": "saddlebrown",
    "CyberSheep": "cyan",
    "Grass": "lime",            # Jasna, limonkowa trawa
    "SowThistle": "yellow",
    "Guarana": "red",
    "Belladonna": "purple",
    "Hogweed": "magenta"
}

# Nowe okienko dialogowe z listą rozwijaną do wyboru zwierząt/roślin
class SpawnDialog(tk.Toplevel):
    def __init__(self, parent):
        super().__init__(parent)
        self.title("Kreator organizmu")
        self.result = None
        self.geometry("250x120")
        self.resizable(False, False)

        tk.Label(self, text="Wybierz organizm do dodania:").pack(pady=10)

        # POPRAWKA: Wpisujemy dokładne nazwy klas z organisms.py
        self.combo = ttk.Combobox(self, values=[
            "Wolf", "Sheep", "Fox", "Turtle", "Antelope", "CyberSheep",
            "Grass", "SowThistle", "Guarana", "Belladonna", "SosnowskysHogweed"
        ], state="readonly")
        self.combo.pack(padx=10, pady=5)
        self.combo.current(0)

        tk.Button(self, text="Dodaj na mapę", command=self.on_add).pack(pady=5)

        self.transient(parent)
        self.grab_set()
        parent.wait_window(self)

    def on_add(self):
        self.result = self.combo.get()
        self.destroy()

class GameWindow:
    def __init__(self, master, world: World):
        self.master = master
        self.world = world
        self.cell_size = 30
        self.margin = 20  # MARGINES: Zapobiega ucinaniu mapy!
        self.master.title("Wirtualny Świat - Symulator")

        # --- PANEL PÓŁNOCNY (HUD) ---
        top_frame = tk.Frame(master)
        top_frame.pack(side=tk.TOP, fill=tk.X, pady=5)

        tk.Label(top_frame, text="Cyprian Księżopolski, Indeks: 208132", font=("Arial", 12, "italic")).pack(
            side=tk.LEFT, padx=20)
        self.lbl_turn = tk.Label(top_frame, text="Tura: 0", font=("Arial", 14, "bold"))
        self.lbl_turn.pack(side=tk.LEFT, padx=20)
        self.lbl_ability = tk.Label(top_frame, text="Tarcza Alzura: Gotowa", font=("Arial", 12, "bold"), fg="blue")
        self.lbl_ability.pack(side=tk.LEFT, padx=20)

        # --- CENTRUM (Mapa) ---
        # Dodajemy margines do całkowitej wielkości płótna, żeby się wszystko swobodnie zmieściło
        width_offset = self.cell_size // 2 if isinstance(self.world.map, HexMap) else 0
        c_width = self.world.map.width * self.cell_size + width_offset + (self.margin * 2)
        c_height = self.world.map.height * self.cell_size + (self.margin * 2)

        self.canvas = tk.Canvas(master, width=c_width, height=c_height, bg="white")
        self.canvas.pack(side=tk.LEFT, padx=10, pady=10)
        self.canvas.bind("<Button-1>", self.on_canvas_click)

        # --- PRAWA (Logi) ---
        log_frame = tk.Frame(master)
        log_frame.pack(side=tk.RIGHT, fill=tk.Y, padx=10, pady=10)
        tk.Label(log_frame, text="Dziennik Zdarzeń").pack()
        self.log_text = tk.Text(log_frame, width=40, height=25, state=tk.DISABLED)
        self.log_text.pack()

        # --- DÓŁ (Narzędzia) ---
        bottom_frame = tk.Frame(master)
        bottom_frame.pack(side=tk.BOTTOM, fill=tk.X, pady=5)
        tk.Button(bottom_frame, text="Zapisz", command=self.save_game).pack(side=tk.LEFT, padx=10)
        tk.Button(bottom_frame, text="Wczytaj", command=self.load_game).pack(side=tk.LEFT, padx=10)

        self.master.bind("<Key>", self.on_key_press)
        self.update_gui()

    def update_gui(self):
        self.canvas.delete("all")
        self.lbl_turn.config(text=f"Tura: {self.world.turn}")

        human = self.world.get_human()
        if human:
            if human.ability_timer > 0:
                self.lbl_ability.config(text=f"Tarcza Aktywna ({human.ability_timer})", fg="green")
            elif human.ability_cooldown > 0:
                self.lbl_ability.config(text=f"Tarcza Cooldown ({human.ability_cooldown})", fg="red")
            else:
                self.lbl_ability.config(text="Tarcza Alzura: Gotowa", fg="blue")
        else:
            self.lbl_ability.config(text="Człowiek martwy", fg="black")

        # Rysowanie mapy z uwzględnieniem MARGINESU
        for y in range(self.world.map.height):
            for x in range(self.world.map.width):
                # Odsunięcie od lewej i górnej krawędzi
                x_pos = (x * self.cell_size) + self.margin
                y_pos = (y * self.cell_size) + self.margin

                if isinstance(self.world.map, HexMap) and y % 2 != 0:
                    x_pos += self.cell_size // 2

                org = self.world.get_organism_at(Position(x, y))
                color = COLORS.get(org.draw(), "white") if org else "white"

                if isinstance(self.world.map, HexMap):
                    pts = [x_pos + 15, y_pos, x_pos + 30, y_pos + 7, x_pos + 30, y_pos + 22,
                           x_pos + 15, y_pos + 30, x_pos, y_pos + 22, x_pos, y_pos + 7]
                    self.canvas.create_polygon(pts, fill=color, outline="black")
                else:
                    self.canvas.create_rectangle(x_pos, y_pos, x_pos + self.cell_size, y_pos + self.cell_size,
                                                 fill=color, outline="black")

        # Aktualizacja logów
        self.log_text.config(state=tk.NORMAL)
        self.log_text.delete(1.0, tk.END)
        for log in self.world.logs:
            self.log_text.insert(tk.END, log + "\n")
        self.log_text.config(state=tk.DISABLED)

    def on_canvas_click(self, event):
        # Korygujemy pozycję myszy o nasz margines
        raw_x = event.x - self.margin
        raw_y = event.y - self.margin

        # Zapobiega klikaniu w sam margines poza mapą
        if raw_x < 0 or raw_y < 0:
            return

        grid_y = raw_y // self.cell_size
        offset = self.cell_size // 2 if isinstance(self.world.map, HexMap) and grid_y % 2 != 0 else 0
        grid_x = (raw_x - offset) // self.cell_size

        pos = Position(grid_x, grid_y)
        if self.world.map.is_position_valid(pos) and not self.world.get_organism_at(pos):
            # Wywołujemy nasze nowe okienko z listą rozwijaną
            dialog = SpawnDialog(self.master)
            if dialog.result:
                org_class = getattr(organisms, dialog.result, None)
                if org_class:
                    self.world.add_organism(org_class(pos, self.world))
                    self.update_gui()

    def on_key_press(self, event):
        human = self.world.get_human()
        if not human: return
        pos = human.position
        moved = False

        if event.keysym == 'Up':
            human.next_move, moved = Position(pos.x, pos.y - 1), True
        elif event.keysym == 'Down':
            human.next_move, moved = Position(pos.x, pos.y + 1), True
        elif event.keysym == 'Left':
            human.next_move, moved = Position(pos.x - 1, pos.y), True
        elif event.keysym == 'Right':
            human.next_move, moved = Position(pos.x + 1, pos.y), True
        elif event.keysym == 't':
            human.activate_ability()
            self.update_gui()

        if moved:
            self.world.take_turn()
            self.update_gui()

    def save_game(self):
        self.world.save_to_file("savegame.txt")
        messagebox.showinfo("Sukces", "Zapisano grę!")

    def load_game(self):
        self.world.load_from_file("savegame.txt")
        self.update_gui()
        messagebox.showinfo("Sukces", "Wczytano grę!")