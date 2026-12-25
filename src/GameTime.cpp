#include "GameTime.hpp"

#include <iomanip>
#include <iostream>

void GameTime::displayTime() const {
  std::cout << std::setfill('0') << std::setw(2) << hours << ':' << std::setw(2)
            << minutes << '\n';
}

void GameTime::updateRealTime() {
  const auto currentTime = std::chrono::steady_clock::now();

  const std::chrono::duration<double> elapsedTime =
      currentTime - lastRealUpdate;

  lastRealUpdate = currentTime;

  fractionalMinutes += elapsedTime.count() * 1.2;

  const long long elapsedMinutes = static_cast<long long>(fractionalMinutes);

  if (elapsedMinutes > 0) {
    advanceTime(elapsedMinutes);
    fractionalMinutes -= static_cast<double>(elapsedMinutes);
  }
}

void GameTime::advanceTime(long long additionalMinutes) {
  if (additionalMinutes <= 0) {
    return;
  }

  constexpr long long minutesPerDay = 24 * 60;
  constexpr long long nightStart = 23 * 60;

  const long long currentTotalMinutes = hours * 60 + minutes;
  const long long newTotalMinutes = currentTotalMinutes + additionalMinutes;

  long long nextNightStart =
      (currentTotalMinutes / minutesPerDay) * minutesPerDay + nightStart;

  if (nextNightStart <= currentTotalMinutes) {
    nextNightStart += minutesPerDay;
  }

  if (newTotalMinutes >= nextNightStart) {
    nightPending = true;
  }

  const long long daysPassed = newTotalMinutes / minutesPerDay;

  if (daysPassed > 0) {
    dayOfWeek = (dayOfWeek + static_cast<int>(daysPassed % 7)) % 7;

    if (nightPending) {
      dayAdvancedDuringNight = true;
    }
  }

  const long long minutesOfDay = newTotalMinutes % minutesPerDay;

  hours = static_cast<int>(minutesOfDay / 60);
  minutes = static_cast<int>(minutesOfDay % 60);
}

void GameTime::sleepUntilMorning() {
  if (!dayAdvancedDuringNight) {
    dayOfWeek = (dayOfWeek + 1) % 7;
  }

  hours = 6;
  minutes = 0;

  nightPending = false;
  dayAdvancedDuringNight = false;
  fractionalMinutes = 0.0;

  lastRealUpdate = std::chrono::steady_clock::now();
}

std::string GameTime::getPeriod() const {
  if (nightPending) {
    return "Ночь";
  }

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
  const std::string days[] = {"Понедельник", "Вторник", "Среда",      "Четверг",
                              "Пятница",     "Суббота", "Воскресенье"};

  return days[dayOfWeek];
}