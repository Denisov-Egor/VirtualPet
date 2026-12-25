#ifndef GAME_TIME_HPP
#define GAME_TIME_HPP

#include <chrono>
#include <string>

class GameTime {
private:
  int hours = 6;
  int minutes = 0;
  int dayOfWeek = 0;

  bool nightPending = false;
  bool dayAdvancedDuringNight = false;

  std::chrono::steady_clock::time_point lastRealUpdate =
      std::chrono::steady_clock::now();

  double fractionalMinutes = 0.0;
public:
  void displayTime() const;
  void updateRealTime();
  void advanceTime(long long additionalMinutes);
  void sleepUntilMorning();

  std::string getDayOfWeek() const;

  std::string getPeriod() const;
};

#endif