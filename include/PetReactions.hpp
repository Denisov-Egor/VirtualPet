#ifndef PET_REACTIONS_HPP
#define PET_REACTIONS_HPP

#include <map>
#include <random>
#include <string>
#include <vector>

enum class ReactionType {
  Greeting,
  Feeding,
  Playing,
  Petting,
  Sleeping,
  Refusal,
  Viewing
};

class PetReactions {
private:
  std::mt19937 generator;

  std::map<ReactionType, std::vector<std::string>> reactions;
public:
  PetReactions();

  std::string getRandomReaction(ReactionType type);
};

#endif