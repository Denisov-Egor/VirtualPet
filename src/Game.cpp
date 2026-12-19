#include "Game.hpp"
#include "Logo.hpp"
#include "Pet.hpp"

#include <iostream>

void Game::run()
{
  Pet pet;

  displayLogo();

  std::cout << "Добро пожаловать в Virtual Pet!\n\n";

  pet.displayInfo();

  std::cout << "\n===== ВИРТУАЛЬНЫЙ ПИТОМЕЦ =====\n\n";
  std::cout << "1. Покормить\n";
  std::cout << "2. Посмотреть питомца\n";
  std::cout << "0. Выйти\n\n";
  std::cout << "Выберите действие: ";
}