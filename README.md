# Wirtualny Świat: ecosystem simulation in C++, Java and Python

A turn-based simulation of a world of animals and plants. The same object-oriented design is implemented in three languages. Each organism has its own rules for moving, fighting and reproducing. The player controls a human with a special ability.

## Versions
| Folder | Language | Interface |
|---|---|---|
| `cpp/` | C++ (CMake) | console |
| `java/` | Java | Swing GUI, square and hexagonal maps, save and load |
| `python/` | Python | tkinter GUI, square and hexagonal maps, save and load |

## Organisms
- **Animals:** wolf, sheep, fox, turtle, antelope, cyber-sheep, human
- **Plants:** grass, sow thistle, guarana, belladonna, Sosnowsky's hogweed

## What it shows
Inheritance, polymorphism, abstract classes, collision handling between organisms, and separation of the world model from the map topology and the interface.

## Run
- **C++:** `cd cpp && cmake -B build && cmake --build build`, or open `cpp/` in CLion
- **Java:** open `java/` in IntelliJ IDEA and run `Main`
- **Python:** `python python/main.py` (only the standard library is needed)
