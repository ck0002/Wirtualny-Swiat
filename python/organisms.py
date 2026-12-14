from abc import ABC, abstractmethod
import random
from map_engine import Position


class Organism(ABC):
    def __init__(self, position: Position, world, strength: int, initiative: int):
        self._position = position
        self._world = world
        self._strength = strength
        self._initiative = initiative
        self._age = 0
        self._is_dead = False

    @property
    def position(self) -> Position: return self._position

    @position.setter
    def position(self, value: Position): self._position = value

    @property
    def strength(self) -> int: return self._strength

    @strength.setter
    def strength(self, value: int): self._strength = value

    @property
    def initiative(self) -> int: return self._initiative

    @property
    def age(self) -> int: return self._age

    @property
    def is_dead(self) -> bool: return self._is_dead

    def grow_older(self): self._age += 1

    def die(self): self._is_dead = True

    @abstractmethod
    def action(self): pass

    @abstractmethod
    def collision(self, attacker: 'Organism'): pass

    @abstractmethod
    def draw(self) -> str: pass

    # --- POLIMORFICZNE HOOKI SPECJALNE
    def has_deflected_attack(self, attacker: 'Organism') -> bool:
        """Domyślnie organizm nie odbija ataku."""
        return False

    def evades_attack(self, opponent: 'Organism') -> bool:
        """Domyślnie organizm nie ucieka z walki."""
        return False


class Animal(Organism):
    def action(self):
        neighbors = self._world.map.get_neighbors(self.position)
        if not neighbors: return
        target_pos = random.choice(neighbors)
        self._make_move(target_pos)

    def _make_move(self, target_pos: Position):
        target_org = self._world.get_organism_at(target_pos)
        original_pos = self.position

        if target_org and target_org != self and not target_org.is_dead:
            # Mechanika rozmnażania
            if type(self) == type(target_org):
                self._breed(original_pos)
                return
            else:
                # Wywołanie łańcucha kolizji
                target_org.collision(self)

        # WEJŚCIE NA POLE:
        # Aktualizacja wektora pozycji tylko jeśli miejsce docelowe jest teraz puste
        # (przeciwnik zginął, uciekł, lub pole było puste od początku).
        # Warunek `self.position == original_pos` zapobiega ruchowi, jeśli atakujący
        # sam musiał uciec z walki (np. Antylopa) na inne losowe pole.
        if not self.is_dead and self.position == original_pos:
            current_target = self._world.get_organism_at(target_pos)
            if not current_target or current_target == self:
                self.position = target_pos

    def collision(self, attacker: Organism):
        # 1. Obrońca próbuje uciec (np. Antylopa atakowana)
        if self.evades_attack(attacker):
            return

        # 2. Obrońca próbuje odbić atak (np. Żółw / Tarcza Alzura)
        if self.has_deflected_attack(attacker):
            return

        # 3. Atakujący próbuje uciec (np. Antylopa wchodząca w Wilka)
        if attacker.evades_attack(self):
            return

        # 4. Standardowa ewaluacja siły
        if attacker.strength >= self.strength:
            self._world.add_log(f"{attacker.draw()} zabija {self.draw()}!")
            self.die()
        else:
            self._world.add_log(f"{self.draw()} broni się i zabija {attacker.draw()}!")
            attacker.die()

    def _breed(self, pos: Position):
        neighbors = self._world.map.get_neighbors(pos)
        free_spots = [p for p in neighbors if not self._world.get_organism_at(p)]
        if free_spots:
            child_pos = random.choice(free_spots)
            child = type(self)(child_pos, self._world)
            self._world.add_organism(child)
            self._world.add_log(f"Narodził(a) się nowy/a {self.draw()}!")


# --- KONKRETNE ZWIERZĘTA ---

class Wolf(Animal):
    def __init__(self, pos, world): super().__init__(pos, world, 9, 5)

    def draw(self): return "Wolf"


class Sheep(Animal):
    def __init__(self, pos, world): super().__init__(pos, world, 4, 4)

    def draw(self): return "Sheep"


class Fox(Animal):
    def __init__(self, pos, world):
        super().__init__(pos, world, 3, 7)

    def draw(self):
        return "Fox"

    def action(self):
        neighbors = self._world.map.get_neighbors(self.position)
        safe_spots = []
        for p in neighbors:
            org = self._world.get_organism_at(p)
            if not org or org.strength <= self.strength:
                safe_spots.append(p)
        if safe_spots:
            self._make_move(random.choice(safe_spots))


class Turtle(Animal):
    def __init__(self, pos, world):
        super().__init__(pos, world, 2, 1)

    def draw(self):
        return "Turtle"

    def action(self):
        if random.random() < 0.25:
            super().action()

    def has_deflected_attack(self, attacker: Organism) -> bool:
        if attacker.strength < 5:
            self._world.add_log(f"{self.draw()} odpiera atak {attacker.draw()}!")
            return True
        return False


class Antelope(Animal):
    def __init__(self, pos, world):
        super().__init__(pos, world, 4, 4)

    def draw(self):
        return "Antelope"

    def action(self):
        neighbors = self._world.map.get_neighbors(self.position, distance=2)
        if neighbors: self._make_move(random.choice(neighbors))

    def evades_attack(self, opponent: Organism) -> bool:
        if random.random() < 0.5:
            neighbors = self._world.map.get_neighbors(self.position)
            free_spots = [p for p in neighbors if not self._world.get_organism_at(p)]
            if free_spots:
                self.position = random.choice(free_spots)
                self._world.add_log(f"{self.draw()} ucieka przed {opponent.draw()}!")
                return True
        return False


class CyberSheep(Animal):
    def __init__(self, pos, world):
        super().__init__(pos, world, 11, 4)

    def draw(self):
        return "CyberSheep"

    def action(self):
        hogweed = self._find_hogweed()
        if hogweed:
            self._move_towards(hogweed.position)
        else:
            super().action()

    def _find_hogweed(self):
        hogweeds = [o for o in self._world.organisms if isinstance(o, SosnowskysHogweed) and not o.is_dead]
        if not hogweeds: return None
        return min(hogweeds,
                   key=lambda h: (h.position.x - self.position.x) ** 2 + (h.position.y - self.position.y) ** 2)

    def _move_towards(self, target: Position):
        neighbors = self._world.map.get_neighbors(self.position)
        best_move = min(neighbors, key=lambda p: (p.x - target.x) ** 2 + (p.y - target.y) ** 2, default=None)
        if best_move: self._make_move(best_move)


class Human(Animal):
    def __init__(self, pos, world):
        super().__init__(pos, world, 5, 4)
        self.next_move = None
        self.ability_timer = 0
        self.ability_cooldown = 0

    def draw(self):
        return "Human"

    def activate_ability(self):
        if self.ability_timer == 0 and self.ability_cooldown == 0:
            self.ability_timer = 5
            self._world.add_log("Tarcza Alzura Aktywna!")

    def action(self):
        if self.ability_timer > 0:
            self.ability_timer -= 1
            if self.ability_timer == 0: self.ability_cooldown = 5
        elif self.ability_cooldown > 0:
            self.ability_cooldown -= 1

        if self.next_move and self._world.map.is_position_valid(self.next_move):
            self._make_move(self.next_move)
        self.next_move = None

    # Oskryptowane wejście w kolizję, gdy to gracz z Tarczą wchodzi w potwora
    def _make_move(self, target_pos: Position):
        target_org = self._world.get_organism_at(target_pos)

        if target_org and self.ability_timer > 0 and not target_org.is_dead:
            if isinstance(target_org, Animal):
                neighbors = self._world.map.get_neighbors(target_pos)
                free_spots = [p for p in neighbors if not self._world.get_organism_at(p)]
                if free_spots:
                    target_org.position = random.choice(free_spots)
                    self._world.add_log(f"Tarcza Alzura odpycha {target_org.draw()} z drogi!")
                    self.position = target_pos
                else:
                    self._world.add_log(f"Tarcza Alzura uderza w {target_org.draw()}, brak miejsca na odepchnięcie!")
                return

        super()._make_move(target_pos)

    # Oskryptowana obrona, gdy potwór wchodzi w Gracza
    def has_deflected_attack(self, attacker: Organism) -> bool:
        if self.ability_timer > 0 and isinstance(attacker, Animal):
            neighbors = self._world.map.get_neighbors(self.position)
            free_spots = [p for p in neighbors if not self._world.get_organism_at(p)]
            if free_spots:
                attacker.position = random.choice(free_spots)
                self._world.add_log(f"Tarcza Alzura odrzuca atakującego {attacker.draw()}!")
            else:
                self._world.add_log(f"Tarcza Alzura twardo blokuje {attacker.draw()}!")
            return True
        return False


# --- ROŚLINY ---

class Plant(Organism):
    def __init__(self, pos, world, strength=0):
        super().__init__(pos, world, strength, 0)

    def action(self):
        if random.random() < 0.1: self._spread()

    def collision(self, attacker: Organism):
        self._world.add_log(f"{attacker.draw()} zjada {self.draw()}!")
        self.die()

    def _spread(self):
        neighbors = self._world.map.get_neighbors(self.position)
        free_spots = [p for p in neighbors if not self._world.get_organism_at(p)]
        if free_spots:
            target = random.choice(free_spots)
            self._world.add_organism(type(self)(target, self._world))


class Grass(Plant):
    def draw(self): return "Grass"


class SowThistle(Plant):
    def draw(self): return "SowThistle"

    def action(self):
        for _ in range(3): super().action()


class Guarana(Plant):
    def draw(self): return "Guarana"

    def collision(self, attacker: Organism):
        attacker.strength += 3
        self._world.add_log(f"{attacker.draw()} zjada {self.draw()} (+3 siły)!")
        self.die()


class Belladonna(Plant):
    def __init__(self, pos, world): super().__init__(pos, world, 99)

    def draw(self): return "Belladonna"

    def collision(self, attacker: Organism):
        attacker.die()
        self._world.add_log(f"{attacker.draw()} zjada {self.draw()} i ginie!")
        self.die()


class SosnowskysHogweed(Plant):
    def __init__(self, pos, world):
        super().__init__(pos, world, 10)

    def draw(self):
        return "Hogweed"

    def action(self):
        neighbors = self._world.map.get_neighbors(self.position)
        for p in neighbors:
            org = self._world.get_organism_at(p)
            if isinstance(org, Animal) and not isinstance(org, CyberSheep):
                org.die()
                self._world.add_log(f"{self.draw()} parzy i uśmierca {org.draw()}!")
        super().action()

    def collision(self, attacker: Organism):
        if isinstance(attacker, CyberSheep):
            self._world.add_log(f"{attacker.draw()} niszczy {self.draw()}!")
        else:
            attacker.die()
            self._world.add_log(f"{attacker.draw()} zjada {self.draw()} i ginie!")
        self.die()