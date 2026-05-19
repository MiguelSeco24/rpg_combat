#ifndef WARRIOR_H_
#define WARRIOR_H_

#include "character.h"

class Warrior : public Character {
  public:
    Warrior(const std::string& name, const Stat<int>& hp, int damage)
      : Character{name, hp}, damage_{damage} {}
    void attack(Character& target) override { 
      target.receiveDamage(damage_);
    }
    std::string describe() const override {
      std::ostringstream oss;
      oss << "[Warrior] " << name_ << " HP: " << hp_
          << " ATK: " << damage_;
      return oss.str();
    }
  private:
    int damage_;
};

#endif // WARRIOR_H_