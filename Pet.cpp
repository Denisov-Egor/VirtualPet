#include "Pet.hpp"

#include <iostream>

void Pet::displayInfo() const
{

  std::cout << "=== МОЙ ПИТОМЕЦ ===\n";

  std::cout << "       /\\_/\\\\\n"
            << "      ( o.o )\n"
            << "       > ^ <\n\n";

  std::cout << "Имя: " << name << '\n';
  std::cout << "Сытость: " << satiety << '\n';
  std::cout << "Энергия: " << energy << '\n';
  std::cout << "Настроение: " << mood << '\n';
  std::cout << "Здоровье: " << health << '\n';
}

void Pet::feed()
{
  if (satiety >= 100)
  {
    std::cout << "Питомец уже накормлен!\n";
    return;
  }

  satiety += 20;

  if (satiety > 100)
  {
    satiety = 100;
  }

  std::cout << "Питомец покушал!\n";
}

void Pet::decreaseSatiety()
{
  // Голодный питомец не может выполнять действия.
  if (satiety == 0)
  {
    std::cout << "Питомец голоден! Сначала покорми его.\n";
    return;
  }

  satiety -= 10;

  if (satiety <= 0)
  {
    satiety = 0;
    std::cout << "Питомец голоден! Сначала покорми его.\n";
  }
}