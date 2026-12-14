cmake_minimum_required(VERSION 4.0)
project(projekt_wyspa)

set(CMAKE_CXX_STANDARD 20)

add_executable(projekt_wyspa main.cpp
        Organism.cpp
        Organism.h
        Animal.cpp
        Animal.h
        world.cpp
        world.h
        Plant.cpp
        Plant.h
        animal/Wilk.cpp
        animal/Wilk.h
        plant/Grass.cpp
        plant/Grass.h
        animal/Turtle.cpp
        animal/Turtle.h
        animal/Fox.cpp
        animal/Fox.h
        plant/Dandelion.cpp
        plant/Dandelion.h
        animal/Antelope.cpp
        animal/Antelope.h
        animal/Sheep.cpp
        animal/Sheep.h
        plant/Guarana.cpp
        plant/Guarana.h
        plant/Belladonna.cpp
        plant/Belladonna.h
        plant/Hogweed.cpp
        plant/Hogweed.h
        Human.cpp
        Human.h
)
