#include "Pet.hpp"

#include <iomanip>
#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

void Pet::displayInfo() const {
  std::cout << "\n  " << name << '\n';

  std::cout << "  Сытость:    " << std::setw(3) << satiety
            << "   | Энергия: " << std::setw(3) << energy << '\n';

  std::cout << "  Настроение: " << std::setw(3) << mood
            << "   | Здоровье: " << std::setw(3) << health << '\n';
}

bool Pet::setName(const std::string& newName) {
  std::size_t first = newName.find_first_not_of(" \t\n\r");

  if (newName.empty())
  {
    return false;
  }

  std::size_t last = newName.find_last_not_of(" \t\n\r");

  name = newName.substr(first, last - first + 1);

  return true;  
}

std::string Pet::getName() const{
  return name;
}

bool Pet::feed() {
  if (satiety >= 100) {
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

  return true;
}

bool Pet::decreaseSatiety() {
  if (satiety == 0) {
    return false;
  }

  satiety -= 10;

  if (satiety < 0) {
    satiety = 0;
  }

  updateHealth();

  return true;
}

bool Pet::play() {
  if (energy < 20) {
    return false;
  }

  energy -= 20;
  mood += 15;
  satiety -= 15;

  if (satiety < 0) {
    satiety = 0;
  }

  if (mood > 100) {
    mood = 100;
  }

  updateHealth();

  return true;
}

bool Pet::pet() {
  mood += 10;

  if (mood > 100) {
    mood = 100;
  }

  updateHealth();

  return true;
}

bool Pet::sleep() {
  satiety -= 10;

  if (satiety < 0) {
    satiety = 0;
  }

  energy = 100;

  updateHealth();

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