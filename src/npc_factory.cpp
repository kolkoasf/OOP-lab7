#include "npc_factory.hpp"
#include "bear.hpp"
#include "rogue.hpp"
#include "werewolf.hpp"
#include "wandering_knight.hpp"
#include "squirrel.hpp"
#include "pegasus.hpp"

std::atomic<int> NPCFactory::bear_count{0};
std::atomic<int> NPCFactory::werewolf_count{0};
std::atomic<int> NPCFactory::rogue_count{0};

std::atomic<int> NPCFactory::wandering_knight_count{0};
std::atomic<int> NPCFactory::squirrel_count{0};
std::atomic<int> NPCFactory::pegasus_count{0};

std::string NPCFactory::GenerateBearName() {
  return "Bear" + std::to_string(bear_count.fetch_add(1));
}

std::string NPCFactory::GenerateWerewolfName() {
  return "Werewolf" + std::to_string(werewolf_count.fetch_add(1));
}

std::string NPCFactory::GenerateRogueName() {
  return "Rogue" + std::to_string(rogue_count.fetch_add(1));
}

std::shared_ptr<NPC> NPCFactory::CreateBear(int x, int y) {
  return std::make_shared<Bear>(x, y, GenerateBearName());
}

std::shared_ptr<NPC> NPCFactory::CreateWerewolf(int x, int y) {
  return std::make_shared<Werewolf>(x, y, GenerateWerewolfName());
}

std::shared_ptr<NPC> NPCFactory::CreateRogue(int x, int y) {
  return std::make_shared<Rogue>(x, y, GenerateRogueName());
}

std::string NPCFactory::GenerateWanderingKnightName() {
  return "Knight" + std::to_string(wandering_knight_count.fetch_add(1));
}

std::string NPCFactory::GenerateSquirrelName() {
  return "Squirrel" + std::to_string(squirrel_count.fetch_add(1));
}

std::string NPCFactory::GeneratePegasusName() {
  return "Pegasus" + std::to_string(pegasus_count.fetch_add(1));
}

std::shared_ptr<NPC> NPCFactory::CreateWanderingKnight(int x, int y) {
  return std::make_shared<WanderingKnight>(x, y, GenerateWanderingKnightName());
}

std::shared_ptr<NPC> NPCFactory::CreateSquirrel(int x, int y) {
  return std::make_shared<Squirrel>(x, y, GenerateSquirrelName());
}

std::shared_ptr<NPC> NPCFactory::CreatePegasus(int x, int y) {
  return std::make_shared<Pegasus>(x, y, GeneratePegasusName());
}

std::shared_ptr<NPC> NPCFactory::CreateByType(NpcType type, int x, int y) {
  x = std::max(0, std::min(500, x));
  y = std::max(0, std::min(500, y));
  switch (type) {
    case BearType:
      return CreateBear(x, y);
    case WerewolfType:
      return CreateWerewolf(x, y);
    case RogueType:
      return CreateRogue(x, y);
    case WanderingKnightType:
      return CreateWanderingKnight(x, y);
    case SquirrelType:
      return CreateSquirrel(x, y);
    case PegasusType:
      return CreatePegasus(x, y);
    default:
      return nullptr;
  }
}

std::shared_ptr<NPC> NPCFactory::LoadFromStream(std::istream& is) {
  int typeInt;
  if (!(is >> typeInt)) {
    return nullptr;
  }
  NpcType type = static_cast<NpcType>(typeInt);
  switch (type) {
    case BearType:
      return std::make_shared<Bear>(is);
    case WerewolfType:
      return std::make_shared<Werewolf>(is);
    case RogueType:
      return std::make_shared<Rogue>(is);
    case WanderingKnightType:
      return std::make_shared<WanderingKnight>(is);
    case SquirrelType:
      return std::make_shared<Squirrel>(is);
    case PegasusType:
      return std::make_shared<Pegasus>(is);
    default:
      return nullptr;
  }
}

void NPCFactory::ResetCounters() {
  bear_count = 0;
  werewolf_count = 0;
  rogue_count = 0;
  wandering_knight_count = 0;
  squirrel_count = 0;
  pegasus_count = 0;
}
