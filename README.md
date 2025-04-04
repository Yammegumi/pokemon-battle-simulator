# 🎮 Pokemon Battle Simulator – PJATK C++ Project

This project was created during the second year (June 2022) of studies at the **Polish-Japanese Academy of Information Technology (PJATK)**, as part of the **C++ Programming (PJC)** course.

Author: **Mateusz Łaski**  
Student ID: **s26102**  
Group: **46c**

---

## 🧠 About the Project

This is a **text-based Pokemon battle game**, where the player:

- chooses a team of 6 Pokemons from a pool of 1st-gen creatures,
- fights 4 epic battles against opponents (Misty, Gary, Ash, Oak),
- can **evolve Pokemons**, **use powerful special moves**, and **heal at the Pokemon Center**,
- can save and load game progress.

The game runs in the console and includes classic RPG mechanics:
- stats (HP, level, power, agility),
- Pokemon types and type effectiveness (e.g. water > fire),
- experience system and level-ups,
- unique **special moves** based on Pokemon types.

---

## 🕹️ How to Play

1. Clone the project locally.
2. Make sure you have a `Pokemons.txt` file in the `../data/` directory (next to `Save.txt`).
3. Compile the project:

```bash
g++ main.cpp -o pokemonGame -std=c++17 -pthread
```

4. Run the game:

```bash
./pokemonGame
```

5. Follow the instructions in the terminal — pick your Pokemons and start the battle!

---

## 📁 Project Structure

- `main.cpp` – core game logic (battle system, evolution, menu, saving, etc.)
- `main.hpp` – class definitions and utilities (required for compilation)
- `../data/Pokemons.txt` – input file with available Pokemons
- `../data/Save.txt` – saved game data

---

## 🧩 Key Features

- `generateBasicPokemons()` – loads Pokemons from file
- `fightPhase()` – handles turn-based battle logic
- `evolve()` – evolves Pokemon to the next stage
- `specialMove()` – executes unique type-based special abilities
- `pokeCenter()` – restores all Pokemons' health
- `save()` / `loadSavedGame()` – saves and loads game state
- `start_game()` – game start menu

---

## 📦 Gameplay Highlights

- ✅ Turn-based combat system
- ✅ Attacks with accuracy and dodging
- ✅ Type-based effectiveness
- ✅ Evolution mechanics
- ✅ Team-wide and offensive special abilities
- ✅ Simple Save/load system

---

## 🎓 Summary

This console game is fully written in C++ and showcases:

- use of classes and objects,
- inheritance and polymorphism (based on `main.hpp`),
- file operations,
- vectors and string processing,
- basic algorithms and game logic flow.

---

Thanks for digging up this fossil of a project!

It's rough around the edges (okay, maybe everywhere 😅 from what I remeber everything stopped working on last few hours of deadline), but it was built with heart back in my PJATK days.

I hope to one day remake it into a *cleaner, shinier v2.0* — until then, enjoy this chaotic classic and good luck becoming a Pokémon Master! 🔥