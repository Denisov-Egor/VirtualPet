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

  void feed();
  void decreaseSatiety();
  void play();
  void sleep();
  void pet();
};

#endif