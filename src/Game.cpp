#include "Game.hpp"
#include "Logo.hpp"
#include "Pet.hpp"

#include <iostream>

void Game::menu()
{
  std::cout << "\n===== ВИРТУАЛЬНЫЙ ПИТОМЕЦ =====\n\n";
  std::cout << "1. Покормить\n";
  std::cout << "2. Посмотреть питомца\n";
  std::cout << "0. Выйти\n\n";
  std::cout << "Выберите действие: ";
}

void Game::run()
{
  Pet pet;
  int choice;
  displayLogo();

  std::cout << "Добро пожаловать в Virtual Pet!\n\n";

  pet.displayInfo();

  while (choice != 0)
  {
    menu();
    std::cin >> choice;

    switch (choice)
    {
    case 1:

      break;

    default:
      std::cout << "Ошибка: не верный пункт меню.\n";
      break;
    }
  }
}