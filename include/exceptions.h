#ifndef EXCEPTION_H_
#define EXCEPTION_H_

#include <exception>
#include <string>

template<typename T>
class InvalidStat : public std::exception {
  public:
    InvalidStat(T max, T current)
      : max_{max}, current_{current} {
        if (max_ < T{0}) {
          message_ += "· Max value " + std::to_string(max_) + 
                      " has to be a positive number\n";
        }
        if (current_ < T{0}) {
          message_ += "· Current value " + std::to_string(current_) + 
                      " has to be a positive number\n";
        }
        if (max_ >= T{0} && current_ >= T{0} && current_ > max_) {
          message_ += "· Current value " + std::to_string(current_) + 
                      " has to be greater than max value " + std::to_string(max_) + "\n";
        }
      } 
    
    const char * what() const noexcept override { return message_.c_str(); }
    
  private:
    T max_;
    T current_;
    std::string message_{""};
};

class DeadCharacter : public std::exception {
  public:
    DeadCharacter(const std::string& name)
      : message_{name + " is already dead"} {}
    const char * what() const noexcept override { return message_.c_str(); }
  private:
    std::string message_;
};

class NotEnoughMana : public std::exception {
  public:
    NotEnoughMana(const std::string& name)
      : message_{name + " doesn't have enough mana points"} {}
    const char * what() const noexcept override { return message_.c_str(); }
  private:
    std::string message_;
};

class PartyFull : public std::exception {
  public:
    PartyFull(const std::string& name)
      : message_{name + " can't be added to the party: Party Full"} {}
    const char * what() const noexcept override { return message_.c_str(); }
  private:
    std::string message_;
};

#endif // EXCEPTION_H_