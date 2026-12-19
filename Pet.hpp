#ifndef PET_HPP
#define PET_HPP

#include <string>

class Pet
{
private:
  std::string name;
  int satiety;
  int energy;
  int mood;
  int health;

public:
  Pet(const std::string &petName)
      : name(petName), satiety(100), energy(100), mood(80), health(100) {}

  void displayInfo() const;

  // Управление сытостью
  void feed();
  void decreaseSatiety();
};

#endif