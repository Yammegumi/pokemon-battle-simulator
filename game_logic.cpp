#include <iostream>
#include <random>
#include <sstream>
#include <fstream>
#include <thread>
#include <chrono>
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <filesystem>
#include <stdexcept>
#include "main.hpp"

namespace {
    auto getDataFilePath(std::string const &fileName, bool const &forWrite = false) -> std::string {
        namespace fs = std::filesystem;
        fs::path localDataFolder = fs::path("data");
        fs::path parentDataFolder = fs::path("..") / "data";

        if (forWrite) {
            if (fs::exists(localDataFolder) && fs::is_directory(localDataFolder)) {
                return (localDataFolder / fileName).string();
            }
            if (fs::exists(parentDataFolder) && fs::is_directory(parentDataFolder)) {
                return (parentDataFolder / fileName).string();
            }
            return (localDataFolder / fileName).string();
        }

        fs::path localFilePath = localDataFolder / fileName;
        if (fs::exists(localFilePath) && fs::is_regular_file(localFilePath)) {
            return localFilePath.string();
        }

        fs::path parentFilePath = parentDataFolder / fileName;
        if (fs::exists(parentFilePath) && fs::is_regular_file(parentFilePath)) {
            return parentFilePath.string();
        }

        return localFilePath.string();
    }

    auto clearInputStream() -> void {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    auto readNumberFromInput(int &value) -> bool {
        if (std::cin >> value) {
            return true;
        }
        clearInputStream();
        return false;
    }

    auto findFirstAlivePokemonIndex(std::vector<Pokemon> const &pokemonVector) -> int {
        for (int i = 0; i < static_cast<int>(pokemonVector.size()); i++) {
            if (pokemonVector[i].health > 0) {
                return i;
            }
        }
        return -1;
    }
}

//Generates Random Number from min to max scope
auto getRandomNumber(int min, int max) -> int {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(min, max);
    return dis(gen);
}

//Generates Vector of BasicPokemons of 1st gen Pokemons from file
auto generateBasicPokemons() -> std::vector<BasicPokemon> {
    std::vector<BasicPokemon> pokemonVector;

    auto filePath = getDataFilePath("Pokemons.txt");
    auto file = std::ifstream(filePath);
    if (file.fail())
        throw std::runtime_error("Failed to open file: " + filePath);
    auto line = std::string();
    auto lineSplit = std::vector<std::string>();
    int lineNumber = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }
        std::stringstream ss(line);
        std::string item;
        while (ss >> item) {
            lineSplit.push_back(item);
        }

        if (lineSplit.size() == 3) {
            lineSplit.push_back("1");
        }

        if (lineSplit.size() != 4) {
            throw std::runtime_error("Invalid pokemon line format in Pokemons.txt at line " + std::to_string(lineNumber));
        }

        int evolutionLevel;
        int evolutionPhase;
        try {
            evolutionLevel = std::stoi(lineSplit[2]);
            evolutionPhase = std::stoi(lineSplit[3]);
        }
        catch (std::exception const &) {
            throw std::runtime_error("Invalid pokemon numeric value in Pokemons.txt at line " + std::to_string(lineNumber));
        }

        pokemonVector.push_back(BasicPokemon(lineSplit[0], stringToTypeCast(lineSplit[1]), evolutionLevel, evolutionPhase));
        lineSplit.clear();
    }
    file.close();
    return pokemonVector;
}

//Shuffle and cut Vector to (amountOfPokemons) size and return it
template<typename T>
auto cutShufflePokemonstoPrefferedSize(std::vector<T> pokemonVector, int const &amountOfPokemons) -> std::vector<T> {
    std::vector<T> mainPokemons;
    int properSize = std::clamp(amountOfPokemons, 0, static_cast<int>(pokemonVector.size()));
    for (int i = 0; i < properSize; i++) {
        int randomIndex = getRandomNumber(0, pokemonVector.size() - 1);
        mainPokemons.push_back(pokemonVector[randomIndex]);
        pokemonVector.erase(pokemonVector.begin() + randomIndex);
    }
    return mainPokemons;
}

//Printing table of Pokemons from given vector
auto printPokemons(std::vector<Pokemon> const &vector) -> void {
    std::cout << "Nr.  Name\t\tLevel\tType\tHealth\tPower\tAgility\tCan Evolve" << "\n";
    for (int i = 0; i < vector.size(); i++) {
        if (i < 9)
            std::cout << i + 1 << ".   " << vector[i].name << "\t\t" << vector[i].level << "\t"
                      << typetoStringCast(vector[i].pokemonType) << "\t" << vector[i].health << "\t" << vector[i].power
                      << "\t" << vector[i].agility << "\t" << std::boolalpha << vector[i].canEvolve << "\n";
        else
            std::cout << i + 1 << ".  " << vector[i].name << "\t\t" << vector[i].level << "\t"
                      << typetoStringCast(vector[i].pokemonType) << "\t" << vector[i].health << "\t" << vector[i].power
                      << "\t" << vector[i].agility << "\t" << std::boolalpha << vector[i].canEvolve << "\n";
    }
}

//Checks if given Pokemon is in given vector and returns bool value
auto isInVector(Pokemon const &pokemon, std::vector<Pokemon> const &vector) -> bool {
    for (auto const &i: vector) {
        if (i.name == pokemon.name) {
            return true;
        }
    }
    return false;
}

//Buffs given vector of Pokemons given amount of levels
auto buffPokemonsInVector(std::vector<Pokemon> &vector, int const &levels) -> void {
    int properSize = std::clamp(levels, 0, static_cast<int>(vector.size()));
    for (auto i = 0 ; i < properSize ; i++) {
        vector[i].level += 1;
        vector[i].maxhealth += 10;
        vector[i].health += 10;
        vector[i].power += 2;
        vector[i].agility += 2;
    }
}

//Checks Efectivenness of given Pokemon type against given Pokemon type
auto countEffectiveness(type const &typeOfAttackingPokemon, type const &typeOfAttackedPokemon) -> double {
    switch (typeOfAttackingPokemon) {
        case type::water:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 0.5;
                case type::earth:
                    return 2;
                case type::air:
                    return 1;
                case type::fire:
                    return 2;
                case type::ice:
                    return 1;
                case type::steel:
                    return 1;
            }
            break;
        case type::earth:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 1;
                case type::earth:
                    return 1;
                case type::air:
                    return 0.5;
                case type::fire:
                    return 2;
                case type::ice:
                    return 2;
                case type::steel:
                    return 2;
            }
            break;
        case type::air:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 1;
                case type::earth:
                    return 0.5;
                case type::air:
                    return 1;
                case type::fire:
                    return 1;
                case type::ice:
                    return 2;
                case type::steel:
                    return 0.5;
            }
            break;
        case type::fire:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 0.5;
                case type::earth:
                    return 0.5;
                case type::air:
                    return 1;
                case type::fire:
                    return 1;
                case type::ice:
                    return 2;
                case type::steel:
                    return 2;
            }
            break;
        case type::ice:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 0.5;
                case type::earth:
                    return 2;
                case type::air:
                    return 1;
                case type::fire:
                    return 0.5;
                case type::ice:
                    return 0.5;
                case type::steel:
                    return 1;
            }
            break;
        case type::steel:
            switch (typeOfAttackedPokemon) {
                case type::water:
                    return 2;
                case type::earth:
                    return 1;
                case type::air:
                    return 2;
                case type::fire:
                    return 0.5;
                case type::ice:
                    return 1;
                case type::steel:
                    return 0.5;
            }
            break;
    }
    return 1;
}

//Implementation of Pokemon attack
//Based of given Pokemon stats and ability deal calculated damage to given Pokemon
auto attack(Pokemon &p1, Pokemon &p2, Ability const &ability) -> void {
    if (p1.health <= 0) {
        std::cout << p1.name << " is fainted and can't attack!\n";
        return;
    }

    if (ability.abilityType == ability_type::off) {
        double effectiveness = countEffectiveness(ability.typeOfAbility, p2.pokemonType);
        int damagepower = (int)(((int)(p1.power / 5) * effectiveness * (int)(ability.power / 10))/2);
        int dodgeChance;
        if(p2.agility > 0)
            dodgeChance = ability.accuracy - (p2.agility / 8);
        else
            dodgeChance = 100;

        dodgeChance = std::clamp(dodgeChance, 0, 100);

        if (dodgeChance < getRandomNumber(0, 100)) {
            std::cout << "\n" << p1.name << " used " << ability.name << "\n";
            std::cout << ability.description << "\n";
            std::cout << "Luckly, " << p2.name << " dodged the attack!\n";
        } else {
            std::cout << "\n" << p1.name << " used " << ability.name << "\n";
            std::cout << ability.description << "\n";
            p2.health -= damagepower;
            switch ((int) (effectiveness * 10)) {
                case 20:
                    std::cout << "It was super effective!\n";
                    break;
                case 10:
                    break;
                case 5:
                    std::cout << "It was not very effective...\n";
                    break;
            }
            std::cout << "It dealt " << damagepower << " HP! " << "\n\n";
        }
    } else {
        std::cout << p1.name << " used " << ability.name << "\n";
        std::cout << ability.description << "\n";
        int possibleHealing = (p1.power / 3) * (ability.power / 10);
        int canHeal = p1.maxhealth - p1.health;
        if (canHeal > possibleHealing) {
            p1.health += possibleHealing;
            std::cout << "It healed " << possibleHealing << " HP! " << "\n\n";
        } else {
            p1.health = p1.maxhealth;
            std::cout << "It healed " << canHeal << " HP! " << "\n\n";
        }
    }
}

//Implementation of Pokemon evolving ability
//Evolving given Pokemon by looking on index upper pokemon from vector BasicPokemons, and buffing its stats
auto evolve(Pokemon &pokemon, std::vector<BasicPokemon> const &pokeList) -> void {
    if (pokeList.empty()) {
        std::cout << "Evolution data is not loaded, so your pokemon cannot evolve now.\n";
        return;
    }

    auto isSwapped = false;
    for (int i = 0; i < pokeList.size() && !isSwapped; i++) {
        if (pokeList[i].name == pokemon.name) {
            if (i + 1 >= static_cast<int>(pokeList.size())) {
                pokemon.canEvolve = false;
                std::cout << "Your pokemon does not have next evolution form.\n";
                break;
            }

            std::cout << "WHAT?! YOUR POKEMON IS EVOLVING!\n";
            std::cout << "~ EVOLVING SOUNDS ~\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::cout << "~ EVOLVING SOUNDS ~\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::cout << "~ EVOLVING SOUNDS ~\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::cout << "~     POOOFFF!    ~\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::cout << "\n" << "Your Pokemon evolved into a " << pokeList[i+1].name << "!\n";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            std::cout << "\n" << "Your Pokemon's health is now fully restored!\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));


            pokemon.name = pokeList[i+1].name;
            pokemon.power += 10 * pokemon.evolutionPhase;
            pokemon.agility += 10 * pokemon.evolutionPhase;
            pokemon.maxhealth += 100 * pokemon.evolutionPhase;
            pokemon.health = pokemon.maxhealth;
            pokemon.evolutionPhase = pokeList[i+1].evolutionPhase;
            pokemon.evolutionLevel = pokeList[i+1].nextEvolutionLevel;
            if(pokemon.evolutionLevel == 0) {
                pokemon.canEvolve = false;
            }
            isSwapped = true;
        }
    }
}

//Implementation of Pokemon change players ability
//Changing given Pokemon to other one choosen from Vector of Pokemons
auto swapPokemon(std::vector<Pokemon> &playersVector, int const &currentPokemonIndex) -> int {
    if (playersVector.empty()) {
        return -1;
    }

    std::cout << "Which Pokemon do you want to swap with?\n";
    printPokemons(playersVector);
    int choice;
    std::cout << "Your choice: ";
    while(true) {
        if (!readNumberFromInput(choice)) {
            std::cout << "Invalid choice. Please type a number from 1 to " << playersVector.size() << "\n";
            std::cout << "Your choice: ";
            continue;
        }

        if (choice > 0 && choice <= static_cast<int>(playersVector.size()) && playersVector[choice - 1].health > 0) {
            if (choice - 1 == currentPokemonIndex) {
                std::cout << "You selected the same Pokemon, so no swap happened.\n";
            }
            return choice - 1;
        }

        std::cout << "Invalid choice. You can't swap with fainted Pokemon. Please pick a number from 1 to " << playersVector.size() << "\n";
        std::cout << "Your choice: ";
    }
    return -1;
}

//Implemetation of Pokmon change ability for Opponent
//While enemy Pokemon is fainted, changing given Pokemon to next alive Pokemon from Vector of Pokemons
auto swapPokemonForEnemy(std::vector<Pokemon> const &enemyVector, int const &currentEnemyPokemonIndex) -> int {
    if (enemyVector.empty()) {
        return -1;
    }

    int safeCurrentIndex = currentEnemyPokemonIndex;
    if (safeCurrentIndex < 0 || safeCurrentIndex >= static_cast<int>(enemyVector.size())) {
        safeCurrentIndex = 0;
    }

    int choice = -1;
    for (int i = 1; i <= static_cast<int>(enemyVector.size()); i++) {
        int candidateIndex = (safeCurrentIndex + i) % static_cast<int>(enemyVector.size());
        if (enemyVector[candidateIndex].health > 0) {
            choice = candidateIndex;
            break;
        }
    }

    if (choice == -1) {
        return -1;
    }

    std::cout << "Enemy swapped " << enemyVector[safeCurrentIndex].name << " with " << enemyVector[choice].name << "\n";
    return choice;
}

//Funtion that checks if given vector of Pokemons is fully fainted (all of Pokemons in it have 0 or less health)
auto canPlayerPlay(std::vector <Pokemon> const &playersVector) -> bool {
    for(auto & i : playersVector) {
        if(i.health > 0) {
            return true;
        }
    }
    return false;
}

//Function that prints a menu for the user between fights and returns the selected option from it
auto printMenu() -> int {
    std::cout << "What do you want to do?\n";
    std::cout << "1. Visit the Pokemon Center and heal your Pokemons\n";
    std::cout << "2. Continue to the next epic battle!\n";
    std::cout << "3. Save your game\n";
    std::cout << "4. Exit to main menu\n";
    std::cout << "5. Exit the game\n";
    std::cout << "Your choice: ";
    int choice;
    while(!readNumberFromInput(choice)) {
        std::cout << "Invalid choice. Please choose from 1 to 5 and press Enter\n";
        std::cout << "Your choice: ";
    }
    return choice;
}

//Function that prints fighting table of two vectors of Pokemons, players and enemy
auto printFightingTable(std::vector<Pokemon> const &enemyVector, std::vector<Pokemon> const &playerVector) -> void {
    std::cout << "Here is your opponent's squad : " << "\n";
    std::cout << "----------------------------------------------------" << "\n";
    printPokemons(enemyVector);
    std::cout << "----------------------------------------------------" << "\n";
    std::cout << "Your squad counts: " << "\n";
    std::cout << "----------------------------------------------------" << "\n";
    printPokemons(playerVector);
    std::cout << "----------------------------------------------------" << "\n";
    std::cout << "GET READY FOR THE BATTLE!" << "\n";
    std::cout << "(Type anything and press Enter to continue)" << "\n";
    {
        std::string temp;
        std::cin >> temp;
    }

}

//Implementation of PokeCenter function, which heals all of Pokemons in given vector of Pokemons
auto pokeCenter(std::vector<Pokemon> &playerPokemons) -> void {
    std::cout << "Welcome to the Pokemon Center!" << "\n";
    std::cout << "Your pokemons are getting healed, please wait..." << "\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Your pokemons are getting healed, please wait..." << "\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "Your pokemons are getting healed, please wait..." << "\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "You've successfully healed your pokemons!" << "\n";
    for(auto & a : playerPokemons) {
        a.health = a.maxhealth;
    }
    std::cout<< "(Type anything and press Enter to continue)" << "\n";
    {
        std::string temp;
        std::cin >> temp;
    }
}

//Implementation of Special moves function based on given Pokemon type
auto specialMove(Pokemon const &pokemon, Pokemon &enemyPokemon, std::vector<Pokemon> &playerVector, std::vector<Pokemon> &enemyVector) -> void {
    auto typeOfSpecialMove = pokemon.pokemonType;
    switch(typeOfSpecialMove) {
        case type::water:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "Your pokemon pumps a lot of water into the battleground!" << "\n";
            std::cout << "Enemy pokemons dodge chance for this battle dropped to 0%!" << "\n\n";
            for(auto & a : enemyVector) {
                a.agility = 0;
            }
            break;
        case type::earth:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "Your pokemon buffed your whole squad" << "\n";
            std::cout << "Your pokemons gain 50 more health permanently!" << "\n\n";
            for(auto & a : playerVector) {
                a.maxhealth += 50;
                a.health += 50;
            }
            break;
        case type::air:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "Your pokemon buffed your whole squad" << "\n";
            std::cout << "Your pokemons gain incresed dodge chance permanently!" << "\n\n";
            for(auto & a : playerVector) {
                a.agility += 20;
            }
            break;
        case type::fire:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "It melted enemy Pokemon making him take 1000 damage!" << "\n\n";
            enemyPokemon.health -= 1000;
            break;
        case type::ice:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "It boosts enemy level, without changing their stats!" << "\n";
            std::cout << "Now you will gain more exp for each fainted enemy Pokemon!" << "\n\n";
            for(auto & a : enemyVector) {
                a.level += 10;
            }
            break;
        case type::steel:
            std::cout << "Your " << pokemon.name << " used its special move !" << "\n";
            std::cout << "It plants spikes on the board making all Enemy pokemons lose 30% of health!" << "\n\n";
            for(auto & a : enemyVector) {
                a.health *= 0.7;
            }
            break;
    }

}

//Implementation of a battle function, which is the main part of the game
auto fightPhase(std::vector<BasicPokemon> const &pokemonV, std::vector<Pokemon> &playerVector, std::vector<Pokemon> &enemyVector,
                std::string const &enemyName) -> std::vector<Pokemon> {

    auto gameOver = false;
    auto specialMoveUsed = false;
    int playerPokemonIndex = findFirstAlivePokemonIndex(playerVector);
    int enemyPokemonIndex = findFirstAlivePokemonIndex(enemyVector);

    if (playerPokemonIndex == -1) {
        std::cout << "You've just lost to not even so random enemies, you should be ashamed of yourself!\n";
        std::cout << "Game over!\n";
        exit(0);
    }
    if (enemyPokemonIndex == -1) {
        return playerVector;
    }

    while (!gameOver) {
        if (playerPokemonIndex < 0 || playerPokemonIndex >= static_cast<int>(playerVector.size()) || playerVector[playerPokemonIndex].health <= 0) {
            if (!canPlayerPlay(playerVector)) {
                std::cout << "You've just lost to not even so random enemies, you should be ashamed of yourself!\n";
                std::cout << "Game over!\n";
                std::cout << "Start from the very beginning (or save point if you made one) and please do it better.\n";
                exit(0);
            }
            playerPokemonIndex = swapPokemon(playerVector, playerPokemonIndex);
            if (playerPokemonIndex == -1) {
                std::cout << "No pokemon available for swap.\n";
                exit(0);
            }
        }

        if (enemyPokemonIndex < 0 || enemyPokemonIndex >= static_cast<int>(enemyVector.size()) || enemyVector[enemyPokemonIndex].health <= 0) {
            if (!canPlayerPlay(enemyVector)) {
                gameOver = true;
                break;
            }
            enemyPokemonIndex = swapPokemonForEnemy(enemyVector, enemyPokemonIndex);
            if (enemyPokemonIndex == -1) {
                gameOver = true;
                break;
            }
        }

        auto &player = playerVector[playerPokemonIndex];
        auto &enemy = enemyVector[enemyPokemonIndex];

        std::cout << "\n" << "----------------------------------------------------" << "\n";
        std::cout << "\n" << "Your Pokemon: " << player.name << "\n";
        std::cout << "Health: " << player.health << '/' << player.maxhealth << "\n\n";

        std::cout << enemyName << "'s Pokemon: " << enemy.name << "\n";
        std::cout << "Health: " << enemy.health << '/' << enemy.maxhealth << "\n";

        std::cout << "\n" << "----------------------------------------------------" << "\n\n";
        std::cout << "What would you like to do?" << "\n";
        std::cout << "1. Use Ability Move" << "\n";
        std::cout << "2. Use Special Move" << "\n";
        std::cout << "3. Evolve!" << "\n";
        std::cout << "4. Return Pokemon " << "\n";


        //Player's turn
        int choice;
        std::cout << "Your choice: ";
        while (true) {
            if (!readNumberFromInput(choice)) {
                std::cout << "Invalid choice. Please choose from 1 to 4 and press Enter" << "\n";
                std::cout << "Your choice: ";
                continue;
            }
            if (choice > 0 && choice <= 4) {
                if (choice == 1 || choice == 2 || choice == 4 || (choice == 3 && player.level >= player.evolutionLevel && player.canEvolve && !pokemonV.empty())) {
                    if((choice == 2 && !specialMoveUsed) || choice == 1 || choice == 3 || choice == 4) {
                        switch (choice) {
                            case 1:
                                std::cout << "Choose your ability move from the list below : " << "\n";
                                std::cout << "----------------------------------------------------" << "\n";
                                std::cout << "Nr. " << "Ability Name\tPower\tAccuracy" << "\n";
                                for (int i = 0; i < 4; i++) {
                                    if (player.abilities[i].name.size() > 10) {
                                        std::cout << i + 1 << ".  " << player.abilities[i].name << "\t"
                                                  << player.abilities[i].power << "\t" << player.abilities[i].accuracy
                                                  << "\n";
                                    } else {
                                        std::cout << i + 1 << ".  " << player.abilities[i].name << "\t\t"
                                                  << player.abilities[i].power << "\t" << player.abilities[i].accuracy
                                                  << "\n";
                                    }

                                }
                                std::cout << "----------------------------------------------------" << "\n";
                                std::cout << "Your choice: ";
                                int abilityChoice;
                                while (true) {
                                    if (!readNumberFromInput(abilityChoice)) {
                                        std::cout << "Invalid choice. Please choose from 1 to 4 and press Enter"
                                                  << "\n";
                                        std::cout << "Your choice: ";
                                        continue;
                                    }

                                    if (abilityChoice > 0 && abilityChoice <= 4) {
                                        attack(player, enemy, player.abilities[abilityChoice - 1]);
                                        break;
                                    } else {
                                        std::cout << "Invalid choice. Please choose from 1 to 4 and press Enter"
                                                  << "\n";
                                        std::cout << "Your choice: ";
                                    }
                                }
                                break;
                            case 2:
                                specialMove(player, enemy, playerVector, enemyVector);
                                specialMoveUsed = true;
                                break;
                            case 3:
                                evolve(player, pokemonV);
                                break;
                            case 4:
                                playerPokemonIndex = swapPokemon(playerVector, playerPokemonIndex);
                                break;
                            default:
                                break;
                        }
                        break;
                    }
                    else {
                        std::cout << "You've already used your special move for this battle!" << "\n";
                        std::cout << "Your choice: ";
                    }
                }
                else {
                    if (choice == 3 && pokemonV.empty()) {
                        std::cout << "Evolution data is not loaded, so your pokemon cannot evolve now." << "\n";
                        std::cout << "Your choice: ";
                    }
                    else if (player.canEvolve){
                        std::cout << "Your pokemon cant evolve yet, he needs to be on " << player.evolutionLevel << " level!" << "\n";
                        std::cout << "Your choice: ";
                    }
                    else {
                        std::cout << "Your pokemon dont have next evolution!" << "\n";
                        std::cout << "Your choice: ";
                    }
                }
            }
            else {
                std::cout << "Invalid choice. Please choose from 1 to 4 and press Enter" << "\n";
                std::cout << "Your choice: ";
            }

        }

        auto &playerAfterTurn = playerVector[playerPokemonIndex];
        auto &enemyAfterTurn = enemyVector[enemyPokemonIndex];

        if (enemyAfterTurn.health <= 0) {
            std::cout << enemyName << "'s pokemon fainted!\n";
            int exp = enemyAfterTurn.level * 2;
            playerAfterTurn.experience += exp;
            std::cout << "You gained " << exp << " experience points!" << "\n";
            while(playerAfterTurn.experience >= playerAfterTurn.experienceToNextLevel) {
                playerAfterTurn.level++;
                playerAfterTurn.experience -= playerAfterTurn.experienceToNextLevel;
                playerAfterTurn.power += 1;
                playerAfterTurn.agility += 1;
                playerAfterTurn.maxhealth += 5;
                playerAfterTurn.health += 5;
                std::cout << "Your pokemon leveled up!" << "\n";
            }

            if(!canPlayerPlay(enemyVector)) {
                gameOver = true;
            }
            else{
                enemyPokemonIndex = swapPokemonForEnemy(enemyVector, enemyPokemonIndex);
            }
            continue;
        }

        //Enemy's turn
        choice = getRandomNumber(0,3);

        switch(choice) {
            case 0:
                attack(enemyAfterTurn, playerAfterTurn, enemyAfterTurn.abilities[0]);
                break;
            case 1:
                attack(enemyAfterTurn, playerAfterTurn, enemyAfterTurn.abilities[1]);
                break;
            case 2:
                attack(enemyAfterTurn, playerAfterTurn, enemyAfterTurn.abilities[2]);
                break;
            case 3:
                attack(enemyAfterTurn, playerAfterTurn, enemyAfterTurn.abilities[3]);
                break;
            default:
                break;
        }
        //Checking if player or enemy is dead
        if (playerAfterTurn.health <= 0) {
            std::cout << "Your pokemon fainted!\n";
            if(!canPlayerPlay(playerVector)) {
                std::cout << "You've just lost to not even so random enemies, you should be ashamed of yourself!\n";
                std::cout << "Game over!\n";
                std::cout << "Start from the very beginning (or save point if you made one) and please do it better.\n";
                exit(0);
            }
            else{
                playerPokemonIndex = swapPokemon(playerVector, playerPokemonIndex);
            }
        }
    }
    return playerVector;
}

//Implementation of the save function, stores currentRound and 4 vectors of generated Pokemons in a Save.txt file
auto save(int const &currentRound, std::vector<Pokemon> const &playerVector, std::vector<Pokemon> const &enemyVector1, std::vector<Pokemon> const &enemyVector2,
          std::vector<Pokemon> const &enemyVector3, std::vector<Pokemon> const &enemyVector4) -> void {
    std::string savePath = getDataFilePath("Save.txt", true);
    std::ofstream file(savePath);
    if (file.fail()) {
        throw std::runtime_error("Failed to open file for save: " + savePath);
    }
    file << "R" << currentRound << "\n";

    for(auto & a : playerVector) {
        file << a.name << " ";
        file << typetoStringCast(a.pokemonType) << " ";
        file << a.power << " ";
        file << a.agility << " ";
        file << a.maxhealth << " ";
        file << a.health << " ";
        file << a.level << " ";
        file << a.experience << " ";
        file << a.experienceToNextLevel << " ";
        file << a.evolutionLevel << " ";
        file << a.evolutionPhase << " ";
        file << a.canEvolve << "\n";
    }
    file << "NEXT1\n";
    for(auto & a : enemyVector1) {
        file << a.name << " ";
        file << typetoStringCast(a.pokemonType) << " ";
        file << a.power << " ";
        file << a.agility << " ";
        file << a.maxhealth << " ";
        file << a.health << " ";
        file << a.level << " ";
        file << a.experience << " ";
        file << a.experienceToNextLevel << " ";
        file << a.evolutionLevel << " ";
        file << a.evolutionPhase << " ";
        file << a.canEvolve << "\n";
    }
    file << "NEXT2\n";
    for(auto & a : enemyVector2) {
        file << a.name << " ";
        file << typetoStringCast(a.pokemonType) << " ";
        file << a.power << " ";
        file << a.agility << " ";
        file << a.maxhealth << " ";
        file << a.health << " ";
        file << a.level << " ";
        file << a.experience << " ";
        file << a.experienceToNextLevel << " ";
        file << a.evolutionLevel << " ";
        file << a.evolutionPhase << " ";
        file << a.canEvolve << "\n";
    }
    file << "NEXT3\n";
    for(auto & a : enemyVector3) {
        file << a.name << " ";
        file << typetoStringCast(a.pokemonType) << " ";
        file << a.power << " ";
        file << a.agility << " ";
        file << a.maxhealth << " ";
        file << a.health << " ";
        file << a.level << " ";
        file << a.experience << " ";
        file << a.experienceToNextLevel << " ";
        file << a.evolutionLevel << " ";
        file << a.evolutionPhase << " ";
        file << a.canEvolve << "\n";
    }
    file << "NEXT4\n";
    for(auto & a : enemyVector4) {
        file << a.name << " ";
        file << typetoStringCast(a.pokemonType) << " ";
        file << a.power << " ";
        file << a.agility << " ";
        file << a.maxhealth << " ";
        file << a.health << " ";
        file << a.level << " ";
        file << a.experience << " ";
        file << a.experienceToNextLevel << " ";
        file << a.evolutionLevel << " ";
        file << a.evolutionPhase << " ";
        file << a.canEvolve << "\n";
    }
    file << "NEXT5\n";
    file.close();
}

//Implementation of the load function, loads the Save.txt file and returns a vector of Pokemons
auto loadSavedGame() -> void {

    int battleNumber = 0;
    std::vector<Pokemon> playerVector;
    std::vector<Pokemon> enemyVector1;
    std::vector<Pokemon> enemyVector2;
    std::vector<Pokemon> enemyVector3;
    std::vector<Pokemon> enemyVector4;

    std::vector<Pokemon> temp;


    auto savePath = getDataFilePath("Save.txt");
    auto file = std::ifstream(savePath);

    if (file.fail())
        throw std::runtime_error("Failed to open file: " + savePath);


    auto line = std::string();
    auto lineSplit = std::vector<std::string>();
    int lineNumber = 0;
    while (std::getline(file, line)) {
        lineNumber++;
        if(line.empty()) {
            continue;
        }

        if(line.rfind("R", 0) == 0 && line.size() > 1) {
            try {
                battleNumber = std::stoi(line.substr(1));
            }
            catch (std::exception const &) {
                throw std::runtime_error("Invalid round marker in Save.txt at line " + std::to_string(lineNumber));
            }
            continue;
        }

        if(line == "NEXT1" || line == "NEXT2" || line == "NEXT3" || line == "NEXT4" || line == "NEXT5") {
            if (line == "NEXT1") {
                playerVector = temp;
                temp.clear();
            }
            if (line == "NEXT2") {
                enemyVector1 = temp;
                temp.clear();
            }
            if (line == "NEXT3") {
                enemyVector2 = temp;
                temp.clear();
            }
            if (line == "NEXT4") {
                enemyVector3 = temp;
                temp.clear();
            }
            if (line == "NEXT5") {
                enemyVector4 = temp;
                temp.clear();
            }
        }
        else {
            std::stringstream ss(line);
            std::string item;
            while (ss >> item) {
                lineSplit.push_back(item);
            }

            if (lineSplit.size() != 12) {
                throw std::runtime_error("Invalid pokemon save line format in Save.txt at line " + std::to_string(lineNumber));
            }

            try {
                temp.push_back(Pokemon(lineSplit[0], stringToTypeCast(lineSplit[1]), std::stoi(lineSplit[2]),std::stoi(lineSplit[3]),
                                       std::stoi(lineSplit[4]), std::stoi(lineSplit[5]), std::stoi(lineSplit[6]), std::stoi(lineSplit[7]),
                                       std::stoi(lineSplit[8]), std::stoi(lineSplit[9]), std::stoi(lineSplit[10]), std::stoi(lineSplit[11]) != 0,
                                       generateMoves(stringToTypeCast(lineSplit[1]))));
            }
            catch (std::exception const &) {
                throw std::runtime_error("Invalid pokemon numeric value in Save.txt at line " + std::to_string(lineNumber));
            }
            lineSplit.clear();
        }
    }
    file.close();

    if (battleNumber < 0 || battleNumber > 4) {
        battleNumber = 0;
    }

    std::cout << "\n Loading into last save ... \n";
    std::this_thread::sleep_for(std::chrono::seconds(2));
    std::vector<BasicPokemon> pokeVector = generateBasicPokemons();
    secondphase(battleNumber,pokeVector, playerVector, enemyVector1, enemyVector2, enemyVector3, enemyVector4);
}

//Implementation of Second Phase of the game where game is moving player to the next battle as well where saving is implemented
auto secondphase(int battleNumber, std::vector<BasicPokemon> const &pokemonVector, std::vector<Pokemon> &playerPokemons,
                 std::vector<Pokemon> &mistyPokemons, std::vector<Pokemon> &garyPokemons,
                 std::vector<Pokemon> &ashPokemons, std::vector<Pokemon> &oakPokemons) -> void {
    if (battleNumber < 0 || battleNumber > 4) {
        battleNumber = 0;
    }
    auto gameOver = false;
    while(!gameOver) {
        if (battleNumber == 0) {
            std::cout << "\nNow its time to fight, get yourself ready for battle!\n";
            std::cout << "Your first enemy is Misty! \n";

            printFightingTable(mistyPokemons, playerPokemons);

            playerPokemons = fightPhase(pokemonVector, playerPokemons, mistyPokemons, "Misty");

            battleNumber++;
        }

        if (battleNumber == 1) {
            std::cout << "\n YOU'VE WON THE BATTLE!\n";
            std::cout << "This was just the first step to your big dream of becoming a Pokemon master, keep fighting!\n";
            int choiceForMenu = printMenu();
            while(choiceForMenu <= 0 || choiceForMenu > 5) {
                std::cout << "Invalid choice. Please choose from 1 to 5 and press Enter" << "\n";
                choiceForMenu = printMenu();
            }
            switch (choiceForMenu) {
                case 1:
                    pokeCenter(playerPokemons);
                    break;
                case 2: {
                    std::cout << "\n Your next enemy is Gary!\n";
                    std::cout << "He will be a toughter one! " << "\n";

                    printFightingTable(garyPokemons, playerPokemons);

                    playerPokemons = fightPhase(pokemonVector, playerPokemons, garyPokemons, "Gary");

                    battleNumber++;
                }
                    break;
                case 3:
                    save(battleNumber, playerPokemons, mistyPokemons, garyPokemons, ashPokemons, oakPokemons);
                    std::cout << "\n Your pokemon game have been saved!\n";
                    break;
                case 4:
                    return;
                case 5:
                    std::cout << "Thanks for playing!\n";
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    exit(0);
                    break;
                default:
                    exit(5);
            }
        }

        if (battleNumber == 2) {
            std::cout << "\n YOU'VE WON THE BATTLE!\n";
            std::cout << "Well done for defeating your second opponent, but don't rest on your laurels - you're still halfway there, keep fighting! \n\n";
            int choiceForMenu = printMenu();
            while(choiceForMenu <= 0 || choiceForMenu > 5) {
                std::cout << "Invalid choice. Please choose from 1 to 5 and press Enter" << "\n";
                choiceForMenu = printMenu();
            }
            switch (choiceForMenu) {
                case 1:
                    pokeCenter(playerPokemons);
                    break;
                case 2:
                    std::cout << "\n Your next enemy is Asz Keczup!\n";
                    std::cout << "He will be a toughter one! " << "\n";

                    printFightingTable(ashPokemons, playerPokemons);

                    playerPokemons = fightPhase(pokemonVector, playerPokemons, ashPokemons, "Ash");

                    battleNumber++;
                    break;
                case 3:
                    save(battleNumber, playerPokemons, mistyPokemons, garyPokemons, ashPokemons, oakPokemons);
                    std::cout << "\n Your pokemon game have been saved!\n";
                    break;
                case 4:
                    return;
                case 5:
                    std::cout << "Thanks for playing!\n";
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    exit(0);
                default:
                    exit(5);
            }
        }


        if (battleNumber == 3) {
            std::cout << "\n YOU'VE WON THE BATTLE!\n";
            std::cout << "Now its all coming to the last step, keep fighting!" << "\n";
            int choiceForMenu = printMenu();
            while(choiceForMenu <= 0 || choiceForMenu > 5) {
                std::cout << "Invalid choice. Please choose from 1 to 5 and press Enter" << "\n";
                choiceForMenu = printMenu();
            }
            switch (choiceForMenu) {
                case 1:
                    pokeCenter(playerPokemons);
                    break;
                case 2:
                    std::cout << "\n Your next enemy is big Oak!\n";
                    std::cout << "ITS NOW OR NEVER" << "\n";

                    printFightingTable(oakPokemons, playerPokemons);

                    playerPokemons = fightPhase(pokemonVector, playerPokemons, oakPokemons, "Oak");

                    battleNumber++;
                    break;
                case 3:
                    save(battleNumber, playerPokemons, mistyPokemons, garyPokemons, ashPokemons, oakPokemons);
                    std::cout << "\n Your pokemon game have been saved!\n";
                    break;
                case 4:
                    return;
                case 5:
                    std::cout << "Thanks for playing!\n";
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    exit(0);
                default:
                    exit(5);
            }
        }
        if(battleNumber == 4){
            gameOver = true;
            std::cout << "\n Congratulations! You beat everyone and became the true champion of my little Pokemon production! \n";
            std::cout << "You are the true Pokemon master! \n";
            std::cout << "Do you want to start a new game? (y/n)" << "\n";
            std::string temp;
            std::cout << "> ";
            while(std::cin >> temp){
                if(temp == "y") {
                    std::cout << "Returning to main menu...\n";
                    return;
                }
                if(temp == "n") {
                    std::cout << "Thanks for playing!\n";
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    exit(0);
                }
                std::cout << "Even here you want to break the shit out of this game, im impressed!\n";
                std::cout << "Please put a valid answer (y/n)" << "\n";
                std::cout << "> ";
            }
        }
    }
}

//Implemetation of Generating a game Pokemon play table as well as the players and all enemies vectors of PokemonsZ
auto firstphase() -> void {


    int playersPokemonsAmount = 6;

    std::vector<BasicPokemon> pokemonVector = generateBasicPokemons();
    std::vector<BasicPokemon> pokemonCuttedVector = cutShufflePokemonstoPrefferedSize(pokemonVector, 15);
    std::cout << "Choose your cool 6 pokemons from list below:" << "\n";

    std::vector<Pokemon> gamePokemons;

    for (auto &mainPokemon: pokemonCuttedVector) {
        gamePokemons.push_back(Pokemon(mainPokemon.name, mainPokemon.typeOfPokemon, mainPokemon.nextEvolutionLevel,
                                       mainPokemon.evolutionPhase, generateMoves(mainPokemon.typeOfPokemon)));
    }

    printPokemons(gamePokemons);

    std::vector<Pokemon> playerPokemons;

    for (int i = 0; i < playersPokemonsAmount; i++) {
        int choice;
        std::cout << "Enter number of pokemon you want to choose: ";
        while (true) {
            if (!readNumberFromInput(choice)) {
                std::cout << "Invalid choice. Please choose from 1 to " << gamePokemons.size() << " and press Enter" << "\n";
                std::cout << "Enter number of pokemon you want to choose: ";
                continue;
            }

            if (choice > 0 && choice <= static_cast<int>(gamePokemons.size())) {
                if (!isInVector(gamePokemons[choice - 1], playerPokemons)) {
                    std::cout << "----- Pokemon " << pokemonCuttedVector[choice - 1].name
                              << " has been added to your Backpack! -----" << "\n";
                    playerPokemons.push_back(gamePokemons[choice - 1]);
                    break;
                } else {
                    std::cout << "----- Pokemon " << gamePokemons[choice - 1].name << " is already in your Backpack! -----" << "\n";
                }
            } else {
                std::cout << "Invalid choice. Please choose from 1 to " << gamePokemons.size() << " and press Enter" << "\n";
                std::cout << "Enter number of pokemon you want to choose: ";
            }
        }
    }

    std::vector<Pokemon> mistyPokemons = cutShufflePokemonstoPrefferedSize(gamePokemons, 4);
    std::vector<Pokemon> garyPokemons = cutShufflePokemonstoPrefferedSize(gamePokemons, 6);
    std::vector<Pokemon> ashPokemons = cutShufflePokemonstoPrefferedSize(gamePokemons, 8);
    std::vector<Pokemon> oakPokemons = cutShufflePokemonstoPrefferedSize(gamePokemons, 10);

    buffPokemonsInVector(garyPokemons, 4);
    buffPokemonsInVector(ashPokemons, 8);
    buffPokemonsInVector(oakPokemons, 12);

    secondphase(0, pokemonVector, playerPokemons, mistyPokemons, garyPokemons, ashPokemons, oakPokemons);
}

//Implemetation of main menu where you can choose what you want to do
auto start_game() -> void {

    auto isRunning = true;
    while (isRunning) {
        int choice;
        std::cout << "Welcome to the Pokemon PJATK Project Edition!" << "\n";
        std::cout << "*Pokemon vibes kicking in*" << "\n";
        std::cout << "Please choose option from the menu below:" << "\n";
        std::cout << "1. Start new game" << "\n";
        std::cout << "2. Load game" << "\n";
        std::cout << "3. Credits " << "\n";
        std::cout << "4. Exit" << "\n";

        std::cout << "Your choice: ";
        while(!readNumberFromInput(choice) || (choice != 1 && choice != 2 && choice != 3 && choice != 4)) {
            std::cout << "Invalid choice. Please choose from 1 to 4 and press Enter" << "\n";
            std::cout << "Your choice: ";
        }
        switch (choice) {
            case 1:
                std::cout << "Starting new Game!" << "\n";
                firstphase();
                break;
            case 2:
                std::cout << "Rushing to the Loading Room! ..." << "\n";
                loadSavedGame();
                break;
            case 3:
                std::cout << "Rushing to the Credits! ..." << "\n";
                std::cout << "\n";
                std::cout << "This game was created by: " << "\n";
                std::cout << "Mateusz Laski s26102 group 46c" << "\n";
                std::cout << "(Type anything and press enter to continue)" << "\n";
                {
                    std::string temp;
                    std::cin >> temp;
                }
                break;
            case 4:
                std::cout << "Goodbye!" << "\n";
                std::this_thread::sleep_for(std::chrono::seconds(1));
                isRunning = false;
                break;
            default:
                std::cout << "Invalid choice."<< "\n";
                break;
        }
    }
}
