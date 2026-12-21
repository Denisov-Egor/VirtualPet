#ifndef GAME_HPP
#define GAME_HPP

#include <string>

class Game {
private:
  void menu(const std::string& greeting);
  std::string getRandomGreeting();
  void displaySeparator();

public:
  void run();
};

#endif
