#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <string>
#include <sstream>

#include "stat.h"
#include "exceptions.h"

class Character {
  public:
    Character(const std::string& name, const Stat<int>& hp)
      : name_{name}, hp_{hp} { ++count_; }
    virtual ~Character() { --count_; }
    virtual void attack(Character& target) = 0;
    void receiveDamage(int amount) {
      if (!isAlive()) throw DeadCharacter(name_);
      hp_ -= amount;
    }
    bool isAlive() const { return hp_.current() != 0; }
    virtual std::string describe() const {
      std::ostringstream oss;
      oss << "[Character] " << name_ << " HP: " << hp_;
      return oss.str();
    }
    inline static int totalCharacters() { return count_; }
  protected:
    std::string name_;
    Stat<int> hp_;
  private:
    inline static int count_{0};
};

std::ostream& operator<<(std::ostream& os, const Character& character) {
  os << character.describe();
  return os;
}

#endif // CHARACTER_H_