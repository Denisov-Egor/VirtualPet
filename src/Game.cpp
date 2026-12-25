#include "Game.hpp"
#include "GameTime.hpp"
#include "GameUI.hpp"
#include "Pet.hpp"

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

void Game::run() {
  Pet pet;
  GameTime gameTime;
  GameUI ui;

  int choice = -1;

  const std::string greeting = getRandomGreeting();
  std::string lastAction = "Игра началась! Поздоровайся с питомцем.";

  while (choice != 0) {
    gameTime.updateRealTime();

    ui.displayScreen(pet, gameTime, lastAction, greeting);

    if (!(std::cin >> choice)) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      lastAction = "Ошибка: необходимо ввести число!";
      std::cin.get();

      continue;
    }

    gameTime.updateRealTime();

    switch (choice) {
    case 1:
      lastAction = "Ты посмотрел на своего питомца.";
      break;

    case 2:
      if (pet.feed()) {
        gameTime.advanceTime(30);
        lastAction = "Ты покормил питомца.";
      } else {
        lastAction = "Питомец не голоден.";
      }
      break;

    case 3:
      if (gameTime.getPeriod() == "Ночь") {
        lastAction = "Ночью питомец не хочет играть!";
      } else if (pet.play()) {
        gameTime.advanceTime(60);
        lastAction = "Ты поиграл с питомцем.";
      } else {
        lastAction = "Питомец не хочет играть.";
      }
      break;

    case 4:
      if (pet.pet()) {
        gameTime.advanceTime(15);
        lastAction = "Ты погладил питомца.";
      } else {
        lastAction = "Не удалось погладить питомца.";
      }
      break;

    case 5:
      if (gameTime.getPeriod() != "Ночь") {
        lastAction = "Питомец ложится спать только ночью!";
      } else if (pet.sleep()) {
        gameTime.sleepUntilMorning();
        lastAction = "Питомец поспал. Наступило утро!";
      } else {
        lastAction = "Питомец не смог уснуть.";
      }
      break;

    case 0:
      lastAction = "Игра завершена. До встречи!";
      break;

    default:
      lastAction = "Ошибка: неверный пункт меню.";
      break;
    }
  }

  std::cout << "\nДо встречи! Береги своего питомца!\n";
}
