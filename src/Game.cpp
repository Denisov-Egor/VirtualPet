#include "Game.hpp"

#include "GameTime.hpp"
#include "GameUI.hpp"
#include "Pet.hpp"
#include "PetReactions.hpp"

#include <iostream>
#include <limits>
#include <string>

void Game::run() {
  Pet pet;
  GameTime gameTime;
  GameUI ui;
  PetReactions petReactions;

  int choice = -1;

  const std::string greeting =
      petReactions.getRandomReaction(ReactionType::Greeting);

  std::string lastAction = "Игра началась!";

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
      lastAction = petReactions.getRandomReaction(ReactionType::Viewing);
      break;

    case 2:
      if (pet.feed()) {
        gameTime.advanceTime(30);

        lastAction = "Ты покормил питомца. " +
                     petReactions.getRandomReaction(ReactionType::Feeding);
      } else {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      }
      break;

    case 3:
      if (gameTime.getPeriod() == "Ночь") {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      } else if (pet.play()) {
        gameTime.advanceTime(60);

        lastAction = "Ты поиграл с питомцем. " +
                     petReactions.getRandomReaction(ReactionType::Playing);
      } else {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      }
      break;

    case 4:
      if (pet.pet()) {
        gameTime.advanceTime(15);

        lastAction = "Ты погладил питомца. " +
                     petReactions.getRandomReaction(ReactionType::Petting);
      } else {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      }
      break;

    case 5:
      if (gameTime.getPeriod() != "Ночь") {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      } else if (pet.sleep()) {
        gameTime.sleepUntilMorning();

        lastAction = petReactions.getRandomReaction(ReactionType::Sleeping);
      } else {
        lastAction = petReactions.getRandomReaction(ReactionType::Refusal);
      }
      break;

    case 6: {
      std::string newName;

      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      std::cout << "\nВведите новое имя питомца: ";

      if (std::getline(std::cin, newName)) {
        if (pet.setName(newName)) {
          lastAction = "Имя питомца изменено на: " + pet.getName();
        } else {
          lastAction = "Имя не может состоять только из пробелов.";
        }
      } else {
        choice = 0;
        lastAction = "Ввод завершён.";
      }

      break;
    }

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