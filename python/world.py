from typing import List, Optional
from map_engine import WorldMap, Position
from organisms import Organism, Human
import organisms


class World:
    def __init__(self, game_map: WorldMap):
        self.map = game_map
        self.organisms: List[Organism] = []
        self.turn = 0
        self.logs: List[str] = []

    def add_organism(self, org: Organism):
        self.organisms.append(org)

    def get_organism_at(self, position: Position) -> Optional[Organism]:
        for org in self.organisms:
            if org.position == position and not org.is_dead:
                return org
        return None

    def get_human(self) -> Optional[Human]:
        for org in self.organisms:
            if isinstance(org, Human) and not org.is_dead:
                return org
        return None

    def add_log(self, msg: str):
        self.logs.append(msg)

    def take_turn(self):
        self.turn += 1
        self.logs.clear()
        self.add_log(f"--- TURA {self.turn} ---")

        # Sortowanie wg Inicjatywy (malejąco), potem wg Wieku (malejąco)
        self.organisms.sort(key=lambda x: (x.initiative, x.age), reverse=True)
        current_turn_orgs = list(self.organisms)

        for org in current_turn_orgs:
            if not org.is_dead and org in self.organisms:
                org.action()
                org.grow_older()

        # Czyszczenie zmarłych (Pythonowy removeIf)
        self.organisms = [o for o in self.organisms if not o.is_dead]

    def save_to_file(self, filename: str):
        with open(filename, 'w') as f:
            f.write(f"{self.map.width} {self.map.height} {self.turn}\n")
            for org in self.organisms:
                base = f"{org.draw()} {org.position.x} {org.position.y} {org.strength} {org.initiative} {org.age}"
                if isinstance(org, Human):
                    f.write(f"{base} {org.ability_timer} {org.ability_cooldown}\n")
                else:
                    f.write(f"{base}\n")

    def load_from_file(self, filename: str):
        self.organisms.clear()
        with open(filename, 'r') as f:
            header = f.readline().split()
            self.turn = int(header[2])

            for line in f:
                data = line.split()
                type_name = data[0]
                pos = Position(int(data[1]), int(data[2]))

                # Dynamiczna fabryka na podstawie getattr
                org_class = getattr(organisms, type_name, None)
                if org_class:
                    new_org = org_class(pos, self)
                    new_org.strength = int(data[3])
                    new_org._initiative = int(data[4])
                    new_org._age = int(data[5])

                    if type_name == "Human":
                        new_org.ability_timer = int(data[6])
                        new_org.ability_cooldown = int(data[7])

                    self.add_organism(new_org)