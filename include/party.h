#ifndef PARTY_H_
#define PARTY_H_

#include <algorithm>
#include <stdexcept>
#include <ostream>

#include "character.h"

class Party {
  public:
    Party(size_t capacity)
      : arr_{new Character*[capacity]()}, capacity_{capacity} {}
      
    Party(const Party& other)
        : arr_{new Character*[other.capacity_]()},
          capacity_{other.capacity_},
          pos_{other.pos_} {
      std::copy(other.arr_, other.arr_ + other.pos_, arr_);
    }

    Party& operator=(const Party& other) {
      if (this == &other) return *this;
      delete[] arr_;
      arr_ = new Character*[other.capacity_]();
      capacity_ = other.capacity_;
      pos_ = other.pos_;
      std::copy(other.arr_, other.arr_ + other.pos_, arr_);
      return *this;
    }
    ~Party() { delete[] arr_; }

    void add(Character* c) {
      if (pos_ == capacity_) throw PartyFull(c->describe());
      arr_[pos_++] = c;
    }

    size_t size() const { return pos_; }
    Character* operator[](size_t pos) const {
      if (pos >= pos_) throw std::out_of_range("Index out of range");
      return arr_[pos];
    }

    void eliminateDead() {
      size_t bring_back{0};
      for (size_t i{0}; i < pos_; ++i) {
        if (!arr_[i]->isAlive()){
          arr_[i] = nullptr;
        } else {
          arr_[bring_back++] = arr_[i];
          if (bring_back < i) arr_[i] = nullptr;
        }
      }
      pos_ = bring_back;
    }
  private:
    Character** arr_;
    size_t capacity_;
    size_t pos_{0};
};

std::ostream& operator<<(std::ostream& os, const Party& p) {
  for (size_t i{0}; i < p.size(); ++i) {
    os << *p[i] << "\n";
  }
  return os;
}

#endif // PARTY_H_