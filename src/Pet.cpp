#include "Pet.hpp"

#include <iostream>
#include <iomanip>

void Pet::displayInfo() const {
  std::cout << "\n  " << name << '\n';

  std::cout << "  Сытость:    " << std::setw(3) << satiety
            << "   | Энергия: " << std::setw(3) << energy << '\n';

  std::cout << "  Настроение: " << std::setw(3) << mood
            << "   | Здоровье: " << std::setw(3) << health << '\n';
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

  energy += 15;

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

  if (satiety < 0) {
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
  satiety -= 10;

  if (satiety < 0) {
    satiety = 0;
    std::cout << "Питомец проголодался! Пора его покормить.\n";
  }

  energy = 100;

  updateHealth();

  std::cout << "Питомец сладко поспал и полностью восстановил силы!\n";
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