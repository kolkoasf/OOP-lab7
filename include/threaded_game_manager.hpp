#pragma once

#include <memory>
#include <vector>
#include <queue>
#include <mutex>
#include <shared_mutex>
#include <chrono>
#include <string>
#include <random>
#include <thread>

class GameNPC;
class Observer;

struct FightTask {
  std::shared_ptr<GameNPC> attacker;
  std::shared_ptr<GameNPC> defender;

  FightTask(const std::shared_ptr<GameNPC>& atk, const std::shared_ptr<GameNPC>& def)
      : attacker(atk), defender(def) {
  }
};

class GameNPC : public std::enable_shared_from_this<GameNPC> {
 private:
  int id;
  std::shared_ptr<class NPC> npc_old;
  int x;
  int y;
  bool alive;
  std::vector<std::shared_ptr<Observer>> observers;

 public:
  GameNPC(int _id, const std::shared_ptr<class NPC>& old_npc);

  int GetId() const {
    return id;
  }

  int GetX() const {
    return x;
  }

  int GetY() const {
    return y;
  }

  bool IsAlive() const {
    return alive;
  }

  std::string GetType() const;

  std::string GetName() const;

  std::shared_ptr<class NPC> GetOldNPC() const {
    return npc_old;
  }

  void SetPosition(int new_x, int new_y);

  void Kill();

  void Subscribe(std::shared_ptr<Observer> observer);

  void NotifyFight(const std::shared_ptr<GameNPC>& defender, bool win);
};

class ThreadedGameManager {
 private:
  static constexpr int MAP_SIZE = 100;
  static constexpr int INITIAL_NPCS = 50;
  static constexpr int GAME_DURATION_SECONDS = 30;

  std::vector<std::shared_ptr<GameNPC>> npcs;
  std::queue<FightTask> fight_queue;
  std::vector<std::shared_ptr<Observer>> observers;

  mutable std::shared_mutex npcs_mutex;
  std::mutex fight_queue_mutex;
  mutable std::mutex cout_mutex;

  volatile bool running;
  std::chrono::steady_clock::time_point start_time;
  mutable std::mt19937 gen;

 public:
  ThreadedGameManager();
  ~ThreadedGameManager();

  void Initialize();

  void Run();

  void Stop();

  void AddObserver(std::shared_ptr<Observer> obs);

  void MovementThread();

  void FightThread();

  void MainThread();

  void AddFightTask(const std::shared_ptr<GameNPC>& attacker,
                    const std::shared_ptr<GameNPC>& defender);

  void PrintMap() const;

  void PrintSurvivors() const;

 private:
  bool IsGameRunning() const;

  int DiceRoll() const;

  bool ResolveNPCBattle(const std::shared_ptr<GameNPC>& attacker,
                        const std::shared_ptr<GameNPC>& defender);
};