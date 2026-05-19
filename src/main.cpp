#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <vector>

#include "../include/party.h"
#include "../include/warrior.h"
#include "../include/mage.h"
#include "../include/exceptions.h"
#include "../include/stat.h"

int main(int argc, const char* argv[]) {
  std::ifstream file{argv[1]};
  std::string line;
  std::vector<Character*> characters;
  while (std::getline(file, line)) {
    std::istringstream iss{line};
    std::string type, name; 
    int hp_current, hp_max;
    iss >> type >> name >> hp_current >> hp_max;
    int damage;
    if (type == "warrior") {
      iss >> damage;
      try {
        characters.push_back(new Warrior{name, Stat<int>{hp_max, hp_current}, damage});
      } catch (const InvalidStat<int>& e) {
        std::cerr << e.what() << "\n";
      }
    } else if (type == "mage") {
      int mana_current, mana_max, damage;
      iss >> mana_current >> mana_max >> damage;
      try {
        characters.push_back(new Mage{name, Stat<int>{hp_max, hp_current},
                                          Stat<int>{mana_max, mana_current}, damage});
      } catch(const InvalidStat<int>& e) {
        std::cerr << e.what() << '\n';
      }   
    } else {
      std::cerr << "Character type invalid\n";
      return 1;
    }
  }
  std::cout << "Number of characters: " << Character::totalCharacters() << "\n";
  Party party(Character::totalCharacters());
  for (Character* c : characters) {
    try {
      party.add(c);
    } catch(const PartyFull& e) {
      std::cerr << e.what() << '\n';
    }
  }
  for(size_t j{0}; party.size() > 1; ++j) {
    std::cout << "Round " << j << " starts:\n";
    std::cout << party;
    std::vector<Character*> dead;
    for (size_t i{0}; i < party.size(); ++i) {
      size_t target{i+1};
      if (target == party.size()) target = 0;
      try {
        party[i]->attack(*party[target]);  
      } catch(const NotEnoughMana& e) {
        std::cerr << e.what() << '\n';
      } catch(const DeadCharacter& e) {
        std::cerr << e.what() << '\n';
      }
      if (!party[target]->isAlive()) dead.push_back(party[target]);
    }
    party.eliminateDead();
    for (auto c : dead) delete c;
    std::cout << "Round " << j << " ends:\n";
    std::cout << party;
    std::cout << "\nPress enter for next round\n";
    std::cin.get();
  }
  std::cout << "And the winner is... " << *party[0];
  Mage* winner =dynamic_cast<Mage*>(party[0]);
  if (winner) {
    std::cout << " of course a mage wins!\n";
  } else {
      std::cout << " ooh... well... a warrior won\n";
  }
  delete party[0];
}