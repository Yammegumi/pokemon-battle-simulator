#include <iostream>
#include <string>
#include "main.hpp"

//Start of the game and quick note from the creator
int main() {
    std::cout << "Witaj w mojej malej grze Pokemon " << "\n";
    std::cout << "Gra zostala stworzona na potrzebe projektu PJATK z przedmiotu PJC" << "\n";
    std::cout << "Jest ona w pelni wykonana w jezyku angielskim" << "\n";
    std::cout << "Musisz wybrac 6 pokemonow a nastepnie pokonac nimi 4 przeciwnikow o rosnacym poziomie trudnosci" << "\n";
    std::cout << "Przed rozpoczeciem gry prosze abys stosowal/ala sie wszystkich polecen wyskakujacych na ekranie" << "\n";
    std::cout << "Ataku specialnego mozesz uzywac tylko raz na walke" << "\n";
    std::cout << "To chyba wszystko na start, zycze ci powodzenia i milej gry!" << "\n";
    std::cout << "(Type anything and press enter to continue)" << "\n";
    {
        std::string temp;
        std::cin >> temp;
    }
    start_game();
    return 0;
}
