from abc import ABC, abstractmethod
from dataclasses import dataclass
from typing import List


@dataclass(frozen=True)
class Position:
    x: int
    y: int


class WorldMap(ABC):
    def __init__(self, width: int, height: int):
        self._width = width
        self._height = height

    @property
    def width(self) -> int: return self._width

    @property
    def height(self) -> int: return self._height

    def is_position_valid(self, position: Position) -> bool:
        # Gwarantuje, że nikt nigdy nie wyjdzie poza tablicę
        return 0 <= position.x < self._width and 0 <= position.y < self._height

    @abstractmethod
    def get_neighbors(self, position: Position, distance: int = 1) -> List[Position]:
        pass


class SquareMap(WorldMap):
    def get_neighbors(self, position: Position, distance: int = 1) -> List[Position]:
        neighbors = []
        for dx in range(-distance, distance + 1):
            for dy in range(-distance, distance + 1):
                if dx == 0 and dy == 0:
                    continue
                pos = Position(position.x + dx, position.y + dy)
                if self.is_position_valid(pos):
                    neighbors.append(pos)
        return neighbors


class HexMap(WorldMap):
    def get_neighbors(self, position: Position, distance: int = 1) -> List[Position]:
        if distance == 1:
            return self._get_adjacent(position)

        # Algorytm BFS dla dalekich zasięgów (np. Antylopa - distance=2)
        visited = {position}
        queue = [(position, 0)]
        neighbors = []

        while queue:
            curr_pos, current_dist = queue.pop(0)

            if 0 < current_dist <= distance:
                neighbors.append(curr_pos)

            if current_dist < distance:
                for next_pos in self._get_adjacent(curr_pos):
                    if next_pos not in visited:
                        visited.add(next_pos)
                        queue.append((next_pos, current_dist + 1))

        return neighbors

    def _get_adjacent(self, position: Position) -> List[Position]:
        # Wylicza ścisłe sąsiedztwo 1 pola dla heksagonów (kompensacja offsetu)
        neighbors = []
        x, y = position.x, position.y
        possible_moves = [Position(x - 1, y), Position(x + 1, y)]

        if y % 2 == 0:
            possible_moves.extend([Position(x, y - 1), Position(x + 1, y - 1),
                                   Position(x, y + 1), Position(x + 1, y + 1)])
        else:
            possible_moves.extend([Position(x - 1, y - 1), Position(x, y - 1),
                                   Position(x - 1, y + 1), Position(x, y + 1)])

        for pos in possible_moves:
            if self.is_position_valid(pos):
                neighbors.append(pos)
        return neighbors