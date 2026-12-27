
#include "GameUI.hpp"
#include "Logo.hpp"

#include <cstdlib>
#include <iostream>

void GameUI::clearScreen() {
  std::system("clear");
}

void GameUI::displayHeader() {
  std::cout << "----------------------------------------\n";
  displayLogo();
  std::cout << "----------------------------------------\n";
}

void GameUI::displayGameTime(const GameTime& gameTime) {
  std::cout << "\n  День недели: " << gameTime.getDayOfWeek() << '\n';

  std::cout << "  Игровое время: ";
  gameTime.displayTime();

  std::cout << "  Период: " << gameTime.getPeriod() << '\n';
}

void GameUI::displayPet(const Pet& pet) {
  pet.displayInfo();
}

void GameUI::displayLastAction(const std::string& lastAction) {
  std::cout << "\n----------------------------------------\n";
  std::cout << "  Последнее действие:\n";
  std::cout << "  " << lastAction << '\n';
  std::cout << "----------------------------------------\n";
}

void GameUI::displayMenu(const std::string& greeting) {
  std::cout << "\n  " << greeting << "\n\n";

  std::cout << "  [1] Посмотреть питомца\n";
  std::cout << "  [2] Покормить\n";
  std::cout << "  [3] Поиграть\n";
  std::cout << "  [4] Погладить\n";
  std::cout << "  [5] Уложить спать\n";
  std::cout << "  [6] Изменить имя\n";
  std::cout << "  [0] Выход\n\n";

  std::cout << "  Выбор: ";
}

void GameUI::displayScreen(const Pet& pet, const GameTime& gameTime,
                           const std::string& lastAction,
                           const std::string& greeting) {
  clearScreen();

  displayHeader();
  displayGameTime(gameTime);
  displayPet(pet);
  displayLastAction(lastAction);
  displayMenu(greeting);
}
