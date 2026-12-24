#include "Game.hpp"
#include "GameTime.hpp"
#include "Logo.hpp"
#include "Pet.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>
#include <string>

std::string Game::getRandomGreeting() {
  const std::string greetings[] = {"Мяу! Чем займёмся сегодня?",
                                   "Твой пушистый друг готов к приключениям!",
                                   "Что интересного сделаем сегодня?",
                                   "Пора немного повеселиться!",
                                   "Чем порадуем нашего котика?",
                                   "Мяу! Я рад тебя видеть!",
                                   "Как проведём время вместе?"};

  static std::random_device rd;
  static std::mt19937 generator(rd());
  std::uniform_int_distribution<int> distribution(0, 6);

  return greetings[distribution(generator)];
}

void Game::displaySeparator() {
  std::cout << "\n----------------------------------------\n";
}

void Game::menu(const std::string& greeting) {
  std::cout << '\n';
  std::cout << greeting << "\n\n";

  std::cout << "-------------- МЕНЮ --------------------\n";
  std::cout << "1. Посмотреть питомца\n";
  std::cout << "2. Покормить питомца\n";
  std::cout << "3. Поиграть с питомцем\n";
  std::cout << "4. Погладить питомца\n";
  std::cout << "5. Уложить питомца спать\n";
  std::cout << "0. Выйти из игры\n";
  std::cout << "========================================\n";
  std::cout << "Твой выбор: ";
}

void clearScreen() {
  std::system("clear");
}

void Game::run() {
  Pet pet;
  GameTime gameTime;

  int choice = -1;
  const std::string greeting = getRandomGreeting();

  displayLogo();

  pet.displayInfo();

  while (choice != 0) {
    clearScreen();

    gameTime.updateRealTime();

    std::cout << "========================================\n";
    std::cout << "              VIRTUAL PET\n";
    std::cout << "========================================\n\n";

    std::cout << "  " << gameTime.getDayOfWeek() << "          ";
    gameTime.displayTime();
    std::cout << "  Период: " << gameTime.getPeriod() << "\n";

    pet.displayInfo();

    menu(greeting);

    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      std::cout << "\nОшибка: необходимо ввести число!\n";
      std::cin.get();
      continue;
    }

    gameTime.updateRealTime();

    switch (choice) {
    case 1:
      displaySeparator();
      pet.displayInfo();
      displaySeparator();
      break;

    case 2:
      displaySeparator();

      if (pet.feed()) {
        gameTime.advanceTime(30);
      }

      displaySeparator();
      break;

    case 3:
      displaySeparator();

      if (gameTime.getPeriod() == "Ночь") {
        std::cout << "Ночью питомец не хочет играть!\n";
      } else if (pet.play()) {
        gameTime.advanceTime(60);
      }

      displaySeparator();
      break;

    case 4:
      displaySeparator();

      if (pet.pet()) {
        gameTime.advanceTime(15);
      }

      displaySeparator();
      break;

    case 5:
      displaySeparator();

      if (gameTime.getPeriod() != "Ночь") {
        std::cout << "Питомец ложится спать только ночью!\n";
      } else if (pet.sleep()) {
        gameTime.sleepUntilMorning();
      }

      displaySeparator();
      break;

    case 0:
      std::cout << "\nДо встречи! Береги своего питомца!\n";
      break;

    default:
      std::cout << "\nОшибка: неверный пункт меню.\n\n";
      break;
    }
  }
}