#include "Pet.hpp"

int main() {
  Pet pet("МистерКот");

  pet.displayInfo();

  pet.decreaseSatiety();
  pet.feed();

  pet.displayInfo();

  return 0;
}