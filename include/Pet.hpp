#ifndef PET_HPP
#define PET_HPP

#include <string>

class Pet {
private:
  std::string name;
  int satiety;
  int energy;
  int mood;
  int health;

  void updateHealth();
public:
  Pet()
      : name("МистерКот"), satiety(100), energy(100), mood(100), health(100) {
  }

  void displayInfo() const;

  bool setName(const std::string& newName);
  std::string getName() const;

  bool feed();
  bool decreaseSatiety();
  bool play();
  bool sleep();
  bool pet();
};

#endif