#ifndef GAME_HPP
#define GAME_HPP

#include <string>

class Game {
private:
  std::string getRandomGreeting();
public:
  void run();
};

#endif
