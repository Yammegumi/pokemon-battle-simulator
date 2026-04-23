#pragma once

#include <array>
#include <string>
#include <vector>

//Forward declaration of the getRandomNumber function
auto getRandomNumber(int min, int max) -> int;

//Enum for the different types of Pokemons
enum class type {
    water = 0, earth = 1, air = 2, fire = 3, ice = 4, steel = 5
};

//Enum for the different types of moves
enum class ability_type {
    defensive = 0, offensive = 1, def = defensive, off = offensive
};

//Struct of Ability
struct Ability {
    std::string name;
    std::string description;
    ability_type abilityType;
    type typeOfAbility;
    int power;
    int accuracy;

    Ability(std::string const &name, std::string const &description, ability_type const &abilityType,
            type const &typeOfAbility, int const &power, int const &accuracy);
};

//Struct of Basic Pokemon, without stats and abilities
struct BasicPokemon {
    std::string name;
    type typeOfPokemon;
    int nextEvolutionLevel;
    int evolutionPhase;

    BasicPokemon(std::string const &name, type const &typeOfPokemon, int const &nextEvolutionLevel,
                 int const &EvolutionPhase);
};

//Struct of Pokemon with stats and abilities
struct Pokemon {

    std::string name;
    type pokemonType;
    int power;
    int agility;
    int maxhealth;
    int health;
    int level;
    int experience;
    int experienceToNextLevel;
    int evolutionLevel;
    int evolutionPhase;
    bool canEvolve;
    std::array<Ability, 4> abilities;

    Pokemon(std::string const &name, type const &pokemonType, int const &evolutionLevel, int const &evolutionPhase,
            std::array<Ability, 4> const &abilities);

    Pokemon(const std::string &name, type pokemonType, int power, int agility, int maxhealth, int health, int level,
            int experience, int experienceToNextLevel, int evolutionLevel, int evolutionPhase, bool canEvolve,
            const std::array<Ability, 4> &abilities);
};

//Function that generates an Array of 4 Abilities for a Pokemon based on his type
auto generateMoves(type typeOfPokemon) -> std::array<Ability, 4>;

//Function that cast String to enum class type
auto stringToTypeCast(std::string const &typeOfPokemon) -> type;

//Function that cast enum class type to String
auto typetoStringCast(type const &typeOfPokemon) -> std::string;

//Forward declaration of game functions
auto generateBasicPokemons() -> std::vector<BasicPokemon>;
auto printPokemons(std::vector<Pokemon> const &vector) -> void;
auto isInVector(Pokemon const &pokemon, std::vector<Pokemon> const &vector) -> bool;
auto buffPokemonsInVector(std::vector<Pokemon> &vector, int const &levels) -> void;
auto countEffectiveness(type const &typeOfAttackingPokemon, type const &typeOfAttackedPokemon) -> double;
auto attack(Pokemon &p1, Pokemon &p2, Ability const &ability) -> void;
auto evolve(Pokemon &pokemon, std::vector<BasicPokemon> const &pokeList) -> void;
auto swapPokemon(std::vector<Pokemon> &playersVector, int const &currentPokemonIndex) -> int;
auto swapPokemonForEnemy(std::vector<Pokemon> const &enemyVector, int const &currentEnemyPokemonIndex) -> int;
auto canPlayerPlay(std::vector <Pokemon> const &playersVector) -> bool;
auto printMenu() -> int;
auto printFightingTable(std::vector<Pokemon> const &enemyVector, std::vector<Pokemon> const &playerVector) -> void;
auto pokeCenter(std::vector<Pokemon> &playerPokemons) -> void;
auto specialMove(Pokemon const &pokemon, Pokemon &enemyPokemon, std::vector<Pokemon> &playerVector, std::vector<Pokemon> &enemyVector) -> void;
auto fightPhase(std::vector<BasicPokemon> const &pokemonV, std::vector<Pokemon> &playerVector, std::vector<Pokemon> &enemyVector,
                std::string const &enemyName) -> std::vector<Pokemon>;
auto save(int const &currentRound, std::vector<Pokemon> const &playerVector, std::vector<Pokemon> const &enemyVector1, std::vector<Pokemon> const &enemyVector2,
          std::vector<Pokemon> const &enemyVector3, std::vector<Pokemon> const &enemyVector4) -> void;
auto loadSavedGame() -> void;
auto secondphase(int battleNumber, std::vector<BasicPokemon> const &pokemonVector, std::vector<Pokemon> &playerPokemons,
                 std::vector<Pokemon> &mistyPokemons, std::vector<Pokemon> &garyPokemons,
                 std::vector<Pokemon> &ashPokemons, std::vector<Pokemon> &oakPokemons) -> void;
auto firstphase() -> void;
auto start_game() -> void;
