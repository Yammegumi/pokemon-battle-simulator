#pragma once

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
            type const &typeOfAbility, int const &power, int const &accuracy) : name(name), description(description),
                                                                                abilityType(abilityType),
                                                                                typeOfAbility(typeOfAbility),
                                                                                power(power), accuracy(accuracy) {}
};

//Struct of Basic Pokemon, without stats and abilities
struct BasicPokemon {
    std::string name;
    type typeOfPokemon;
    int nextEvolutionLevel;
    int evolutionPhase;

    BasicPokemon(std::string const &name, type const &typeOfPokemon, int const &nextEvolutionLevel,
                 int const &EvolutionPhase) : name(name), typeOfPokemon(typeOfPokemon),
                                              nextEvolutionLevel(nextEvolutionLevel), evolutionPhase(EvolutionPhase) {}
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
            std::array<Ability, 4> const &abilities) : name(name), pokemonType(pokemonType),
                                                       evolutionLevel(evolutionLevel), evolutionPhase(evolutionPhase),
                                                       abilities(abilities) {
        level = getRandomNumber(10, 40);
        int multiplier = level / 5;
        power = getRandomNumber(30, 100) + multiplier * (evolutionPhase * 2);
        agility = getRandomNumber(30, 100) + multiplier * (evolutionPhase * 2);
        maxhealth = getRandomNumber(100, 300) + multiplier * (evolutionPhase * 2);
        health = maxhealth;
        experience = 0;
        experienceToNextLevel = 20;
        if (evolutionLevel == 0)
            canEvolve = false;
        else
            canEvolve = true;
    }

    Pokemon(const std::string &name, type pokemonType, int power, int agility, int maxhealth, int health, int level,
            int experience, int experienceToNextLevel, int evolutionLevel, int evolutionPhase, bool canEvolve,
            const std::array<Ability, 4> &abilities) : name(name), pokemonType(pokemonType),
                                                                       power(power), agility(agility),
                                                                       maxhealth(maxhealth), health(health),
                                                                       level(level), experience(experience),
                                                                       experienceToNextLevel(experienceToNextLevel),
                                                                       evolutionLevel(evolutionLevel),
                                                                       evolutionPhase(evolutionPhase), canEvolve(canEvolve), abilities(abilities) {}

};

//Function that generates an Array of 4 Abilities for a Pokemon based on his type
auto generateMoves(type typeOfPokemon) -> std::array<Ability, 4> {
    switch (typeOfPokemon) {
        case type::water:
            return std::array<Ability, 4>{
                    Ability("Aqua Jet", "Pokemon lunges at the target at a speed that makes it almost invisible.",ability_type::off, type::water, 50, 100),
                    Ability("Bubble", "A spray of countless bubbles is jetted at the opposing Pokemon.",ability_type::off, type::water, 70, 90),
                    Ability("Hydro Pump","The target is blasted by a huge volume of water launched under great pressure.",ability_type::off, type::water, 100, 60),
                    Ability("Water Ring", "Pokemon surrounds itself with a veil of water.", ability_type::def,type::water, 60, 100)
            };
        case type::earth:
            return std::array<Ability, 4>{
                    Ability("Rock Throw", "Pokemon throws a hard-edged rock at the target.", ability_type::off,type::earth, 50, 100),
                    Ability("Rock Slide", "Pokemon slides down a mountain. The target falls at a high speed.",ability_type::off, type::earth, 70, 90),
                    Ability("Earthquake","Pokemon strikes the ground hard. The target is hit with a powerful earthquake.",ability_type::off, type::earth, 100, 60),
                    Ability("Synthesis", "Pokemon is regenerating himself.", ability_type::def, type::earth, 60, 100)
            };
        case type::air:
            return std::array<Ability, 4>{
                    Ability("Gust", "Pokemon lets out a gust of wind. This attack always loses its accuracy.",ability_type::off, type::air, 50, 100),
                    Ability("Aerial Ace", "Pokemon flings its arms in a completely random direction.",ability_type::off, type::air, 70, 90),
                    Ability("Air Cutter","Pokemon attacks the target with cutting wind that cuts the opposing Pokemon's HP.",ability_type::off, type::air, 100, 60),
                    Ability("Air Dance", "Pokemon starts to circle around the enemy.", ability_type::def, type::air,60, 100)
            };
        case type::fire:
            return std::array<Ability, 4>{
                    Ability("Ember", "Pokemon releases an ember that instantly sets the target's Fire type.",ability_type::off, type::fire, 50, 100),
                    Ability("Fire Spin", "Pokemon spins its body around while shooting out a giant flame.",ability_type::off, type::fire, 70, 90),
                    Ability("Fire Blast", "Pokemon attacks the target with a blast of fire.", ability_type::off,type::fire, 100, 60),
                    Ability("Hellfire", "Pokemon ignites himself, regenerating himself", ability_type::def, type::fire,60, 100)
            };
        case type::ice:
            return std::array<Ability, 4>{
                    Ability("Ice Shard", "Pokemon hurls a sharp chunk of ice at the target.", ability_type::off,type::ice, 50, 100),
                    Ability("Ice Beam", "Pokemon attacks the target with an icy beam.", ability_type::off, type::ice,70, 90),
                    Ability("Blizzard", "Pokemon attacks the opposing team with a blast of freezing air.",ability_type::off, type::ice, 100, 60),
                    Ability("Healing Pulse", "Pokemon use healing pulse.", ability_type::def, type::ice, 60, 100)};
        case type::steel:
            return std::array<Ability, 4>{
                    Ability("Iron Tail","The user stabs the target with a steel tail.",ability_type::off, type::steel, 50, 100),
                    Ability("Iron Head","The user forcefully attacks the target with a steel-hard head.",ability_type::off,type::steel, 70,90),
                    Ability("Iron Beam", "The user attacks the target with a steel beam.",ability_type::off, type::steel, 100, 60),
                    Ability("Healing Squat", "The user use healing squats.", ability_type::def,type::steel, 60, 100)
            };
    }
}

//Function that cast String to enum class type
auto stringToTypeCast(std::string const &typeOfPokemon) -> type {
    if (typeOfPokemon == "Water") {
        return type::water;
    } else if (typeOfPokemon == "Earth") {
        return type::earth;
    } else if (typeOfPokemon == "Air") {
        return type::air;
    } else if (typeOfPokemon == "Fire") {
        return type::fire;
    } else if (typeOfPokemon == "Ice") {
        return type::ice;
    } else if (typeOfPokemon == "Steel") {
        return type::steel;
    }
}

//Function that cast enum class type to String
auto typetoStringCast(type const &typeOfPokemon) -> std::string {
    switch (typeOfPokemon) {
        case type::water:
            return "Water";
        case type::earth:
            return "Earth";
        case type::air:
            return "Air";
        case type::fire:
            return "Fire";
        case type::ice:
            return "Ice";
        case type::steel:
            return "Steel";
    }
}

//Forward Declaration of given 3 funtions/implementations
auto firstphase() -> void;
auto secondphase(int battleNumber, std::vector<BasicPokemon> const &pokemonVector, std::vector<Pokemon> &playerPokemons,
                 std::vector<Pokemon> &mistyPokemons, std::vector<Pokemon> &garyPokemons,
                 std::vector<Pokemon> &ashPokemons, std::vector<Pokemon> &oakPokemons) -> void;
auto start_game() -> void;