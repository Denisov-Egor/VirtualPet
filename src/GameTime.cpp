
#include "GameTime.hpp"

#include <iomanip>
#include <iostream>

void GameTime::displayTime() const {
  std::cout << "Игровое время: " << std::setfill('0') << std::setw(2) << hours
            << ':' << std::setw(2) << minutes << '\n';
}

void GameTime::updateRealTime() {
  const auto currentTime = std::chrono::steady_clock::now();

  const std::chrono::duration<double> elapsedTime =
      currentTime - lastRealUpdate;

  lastRealUpdate = currentTime;

  fractionalMinutes += elapsedTime.count() * 1.2;

  const int elapsedMinutes = static_cast<int>(fractionalMinutes);

  if (elapsedMinutes > 0) {
    advanceTime(elapsedMinutes);
    fractionalMinutes -= elapsedMinutes;
  }
}

void GameTime::advanceTime(int additionalMinutes) {
  minutes += additionalMinutes;

  hours += minutes / 60;
  minutes %= 60;

  hours %= 24;
}

void GameTime::sleepUntilMorning() {
  hours = 6;
  minutes = 0;
  fractionalMinutes = 0.0;
}

std::string GameTime::getPeriod() const {
  if (hours >= 6 && hours < 12) {
    return "Утро";
  }

  if (hours >= 12 && hours < 18) {
    return "День";
  }

  if (hours >= 18 && hours < 23) {
    return "Вечер";
  }

  return "Ночь";
}
