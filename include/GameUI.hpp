
#ifndef GAME_UI_HPP
#define GAME_UI_HPP

#include "GameTime.hpp"
#include "Pet.hpp"

#include <string>

class GameUI {
public:
  void clearScreen();

  void displayHeader();

  void displayGameTime(const GameTime& gameTime);

  void displayPet(const Pet& pet);

  void displayLastAction(const std::string& lastAction);

  void displayMenu(const std::string& greeting);

  void displayScreen(const Pet& pet, const GameTime& gameTime,
                     const std::string& lastAction,
                     const std::string& greeting);
};

#endif
