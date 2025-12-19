#pragma once

#include <string>
#include <unordered_map>

struct NPCStats {
  int movement_distance;
  int kill_distance;
  std::string type_name;
};

class NPCStatsTable {
 private:
  static std::unordered_map<std::string, NPCStats> stats;

 public:
  static const NPCStats& GetStats(const std::string& npc_type);
  static bool IsValidType(const std::string& npc_type);
};

inline std::unordered_map<std::string, NPCStats> NPCStatsTable::stats = {
    {"Bear", {5, 10, "Bear"}},
    {"Rogue", {10, 10, "Rogue"}},
    {"Werewolf", {40, 5, "Werewolf"}},
    {"Squirrel", {5, 5, "Squirrel"}},
    {"WanderingKnight", {30, 10, "WanderingKnight"}},
    {"Pegasus", {30, 10, "Pegasus"}}};

inline const NPCStats& NPCStatsTable::GetStats(const std::string& npc_type) {
  auto it = stats.find(npc_type);
  if (it != stats.end()) {
    return it->second;
  }
  static NPCStats default_stats = {0, 0, "Unknown"};
  return default_stats;
}

inline bool NPCStatsTable::IsValidType(const std::string& npc_type) {
  return stats.find(npc_type) != stats.end();
}