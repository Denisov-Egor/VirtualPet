#include "GameTime.hpp"

#include <iomanip>
#include <iostream>

void GameTime::displayTime() const {
  std::cout << std::setfill('0') << std::setw(2) << hours << ':'
            << std::setw(2) << minutes << '\n';
}

void GameTime::updateRealTime() {
  const auto currentTime = std::chrono::system_clock::now();

  const std::chrono::duration<double> elapsedTime =
      currentTime - lastRealUpdate;

  lastRealUpdate = currentTime;

  if (elapsedTime.count() <= 0.0) {
    return;
  }

  fractionalMinutes += elapsedTime.count() / 10.0;

  const long long elapsedMinutes =
      static_cast<long long>(fractionalMinutes);

  if (elapsedMinutes <= 0) {
    return;
  }

  advanceTime(elapsedMinutes);

  fractionalMinutes -= static_cast<double>(elapsedMinutes);
}

void GameTime::advanceTime(long long additionalMinutes) {
  if (additionalMinutes <= 0) {
    return;
  }

  constexpr long long minutesPerDay = 24 * 60;

  const long long currentTotalMinutes = hours * 60 + minutes;
  const long long newTotalMinutes = currentTotalMinutes + additionalMinutes;

  const long long daysPassed = newTotalMinutes / minutesPerDay;

  if (daysPassed > 0) {
    dayOfWeek =
        (dayOfWeek + static_cast<int>(daysPassed % 7)) % 7;
  }

  const long long minutesOfDay = newTotalMinutes % minutesPerDay;

  hours = static_cast<int>(minutesOfDay / 60);
  minutes = static_cast<int>(minutesOfDay % 60);
}

void GameTime::sleepUntilMorning() {
  updateRealTime();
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

std::string GameTime::getDayOfWeek() const {
  const std::string days[] = {
      "Понедельник", "Вторник", "Среда", "Четверг",
      "Пятница",     "Суббота", "Воскресенье"};

  return days[dayOfWeek];
}