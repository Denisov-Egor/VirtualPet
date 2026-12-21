
#include "Pet.hpp"

#include <iostream>

void Pet::displayInfo() const {
  std::cout << "\n";
  std::cout << "Твой питомец — " << name << "\n";

  std::cout << "Сытость:     " << satiety << "/100\n";
  std::cout << "Энергия:     " << energy << "/100\n";
  std::cout << "Настроение:  " << mood << "/100\n";
  std::cout << "Здоровье:    " << health << "/100\n";
}

bool Pet::feed() {
  if (satiety >= 100) {
    std::cout << "Питомец уже накормлен!\n";
    return false;
  }

  satiety += 20;

  if (satiety > 100) {
    satiety = 100;
  }

  energy += 5;

  if (energy > 100) {
    energy = 100;
  }

  if (satiety == 100) {
    energy = 100;
  }

  updateHealth();

  std::cout << "Питомец покушал!\n";
  return true;
}

bool Pet::decreaseSatiety() {
  if (satiety == 0) {
    std::cout << "Питомец голоден! Сначала покорми его.\n";
    return false;
  }

  satiety -= 10;

  if (satiety <= 0) {
    satiety = 0;
    std::cout << "Питомец голоден! Сначала покорми его.\n";
  }

  updateHealth();
  return true;
}

bool Pet::play() {
  if (energy < 20) {
    std::cout << "Питомец слишком устал и не хочет играть!\n";
    return false;
  }

  energy -= 20;
  mood += 15;
  satiety -= 15;

  if (satiety < 0) {
    satiety = 0;
    std::cout << "Питомец проголодался! Пора его покормить.\n";
  }

  if (mood > 100) {
    mood = 100;
    std::cout << "У питомца максимальное настроение.\n";
  }

  updateHealth();

  std::cout << "Питомец весело поиграл!\n";
  return true;
}

bool Pet::pet() {
  mood += 10;

  if (mood > 100) {
    mood = 100;
    std::cout << "У питомца максимальное настроение.\n";
  }

  updateHealth();

  std::cout << "Питомцу приятно, его погладили!\n";
  return true;
}

bool Pet::sleep() {
  if (energy >= 100) {
    std::cout << "Питомец полон энергии и не хочет спать!\n";
    return false;
  }

  satiety -= 10;

  if (satiety < 0) {
    satiety = 0;
    std::cout << "Питомец проголодался! Пора его покормить.\n";
  }

  energy = 100;

  std::cout << "Питомец полностью восстановил силы!\n";

  updateHealth();

  std::cout << "Питомец сладко поспал!\n";
  return true;
}

void Pet::updateHealth() {
  if (satiety == 0 || energy == 0) {
    health -= 5;
  } else {
    health += 2;
  }

  if (health < 0) {
    health = 0;
  }

  if (health > 100) {
    health = 100;
  }
}
