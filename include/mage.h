#ifndef MAGE_H_
#define MAGE_H_

#include "character.h"

class Mage : public Character {
  public:
    Mage(const std::string& name, const Stat<int>& hp, const Stat<int>& mana, int damage)
      : Character{name, hp}, mana_{mana}, damage_{damage} {}
    void attack(Character& target) override {
      if (mana_.current() < 20) throw NotEnoughMana(name_);
      mana_ -= 20;
      target.receiveDamage(damage_);
    }
    std::string describe() const override {
      std::ostringstream oss;
      oss << "[Mage] " << name_ << " HP: " << hp_
          << " MP: " << mana_ << " SPL: " << damage_;
      return oss.str();
    }
  private:
    Stat<int> mana_;
    int damage_;
};

#endif // MAGE_H_