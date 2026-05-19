#ifndef STAT_H_
#define STAT_H_

#include <ostream>

#include "exceptions.h"

template <typename T>
class Stat {
  public:
    Stat(T max, T current)
      : max_{max}, current_{current} {
        if (current_ < 0 || max_ < 0 || current_ > max_) {
          throw InvalidStat(max_, current_);
        }
      } 
    
    T current() const { return current_; }
    T max() const { return max_; }
    bool isEmpty() const { return current_ == 0; }

    Stat& operator+=(T val) {
      current_ += val;
      if (current_ > max_) current_ = max_;
      return *this;
    }

    Stat& operator-=(T val) {
      current_ -= val;
      if (current_ < T{0}) current_ = T{0};
      return *this;
    }

    bool operator==(const Stat& other) const {
      return max_ == other.max() && current_ == other.current();
    }

  private:
    T max_;
    T current_;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Stat<T>& stat) {
  os << stat.current() << "/" << stat.max();
  return os;
}

#endif // STAT_H_