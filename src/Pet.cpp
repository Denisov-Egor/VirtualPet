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

void Pet::feed() {
  if (satiety >= 100) {
    std::cout << "Питомец уже накормлен!\n";
    return;
  }

  satiety += 20;

  if (satiety > 100) {
    satiety = 100;
  }

  std::cout << "Питомец покушал!\n";
}

void Pet::decreaseSatiety() {
  if (satiety == 0) {
    std::cout << "Питомец голоден! Сначала покорми его.\n";
    return;
  }

  satiety -= 10;

  if (satiety <= 0) {
    satiety = 0;
    std::cout << "Питомец голоден! Сначала покорми его.\n";
  }
}