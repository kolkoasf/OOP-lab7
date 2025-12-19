#include "threaded_game_manager.hpp"
#include "npc_stats.hpp"
#include "npc.hpp"
#include "npc_factory.hpp"
#include "fight_visitor.hpp"
#include "observers.hpp"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <random>
#include <thread>
#include <chrono>

GameNPC::GameNPC(int _id, const std::shared_ptr<NPC>& old_npc)
    : id(_id), npc_old(old_npc), x(old_npc->GetX()), y(old_npc->GetY()), alive(true) {
}

std::string GameNPC::GetType() const {
  return npc_old ? npc_old->GetTypeStr() : "Unknown";
}

std::string GameNPC::GetName() const {
  return npc_old ? npc_old->GetName() : "Unknown";
}

void GameNPC::SetPosition(int new_x, int new_y) {
  x = std::max(0, std::min(100 - 1, new_x));
  y = std::max(0, std::min(100 - 1, new_y));
}

void GameNPC::Kill() {
  alive = false;
}

void GameNPC::Subscribe(std::shared_ptr<Observer> observer) {
  observers.push_back(observer);
}

void GameNPC::NotifyFight(const std::shared_ptr<GameNPC>& defender, bool win) {
  for (auto& obs : observers) {
    obs->OnFight(npc_old, defender->npc_old, win);
  }
}

ThreadedGameManager::ThreadedGameManager() : running(false), gen(std::random_device{}()) {
}

ThreadedGameManager::~ThreadedGameManager() {
  Stop();
}

void ThreadedGameManager::Initialize() {
  std::uniform_int_distribution<> dis_x(0, MAP_SIZE - 1);
  std::uniform_int_distribution<> dis_y(0, MAP_SIZE - 1);
  std::uniform_int_distribution<> type_dis(4, 6);

  for (int i = 0; i < INITIAL_NPCS; ++i) {
    int x = dis_x(gen);
    int y = dis_y(gen);
    int type = type_dis(gen);

    auto npc_old = NPCFactory::CreateByType(static_cast<NpcType>(type), x, y);

    if (npc_old) {
      auto game_npc = std::make_shared<GameNPC>(i, npc_old);

      for (auto& obs : observers) {
        game_npc->Subscribe(obs);
      }

      npcs.push_back(game_npc);
    }
  }

  std::lock_guard<std::mutex> lock(cout_mutex);
  std::cout << "\n==========================================" << std::endl;
  std::cout << "=     ИНИЦИАЛИЗАЦИЯ ИГРЫ    =" << std::endl;
  std::cout << "=========================================" << std::endl;
  std::cout << "= Создано NPC: " << std::setw(23) << INITIAL_NPCS << " =" << std::endl;
  std::cout << "= Размер карты: " << std::setw(21) << MAP_SIZE << "x" << MAP_SIZE << " ="
            << std::endl;
  std::cout << "= Продолжительность: " << std::setw(16) << GAME_DURATION_SECONDS << " сек"
            << " =" << std::endl;
  std::cout << "= Паттерны: Visitor, Observer, Factory =" << std::endl;
  std::cout << "========================================\n" << std::endl;
}

void ThreadedGameManager::AddObserver(std::shared_ptr<Observer> obs) {
  observers.push_back(obs);
  for (auto& npc : npcs) {
    npc->Subscribe(obs);
  }
}

void ThreadedGameManager::Run() {
  running = true;
  start_time = std::chrono::steady_clock::now();

  std::thread t_movement(&ThreadedGameManager::MovementThread, this);
  std::thread t_fight(&ThreadedGameManager::FightThread, this);
  std::thread t_main(&ThreadedGameManager::MainThread, this);

  t_movement.join();
  t_fight.join();
  t_main.join();
}

void ThreadedGameManager::Stop() {
  running = false;
}

bool ThreadedGameManager::IsGameRunning() const {
  auto now = std::chrono::steady_clock::now();
  auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count();
  return elapsed < GAME_DURATION_SECONDS;
}

int ThreadedGameManager::DiceRoll() const {
  std::uniform_int_distribution<> dis(1, 6);
  return dis(const_cast<std::mt19937&>(gen));
}

void ThreadedGameManager::MovementThread() {
  std::uniform_int_distribution<> angle_dis(0, 359);

  while (IsGameRunning()) {
    {
      std::lock_guard<std::shared_mutex> lock(npcs_mutex);

      for (auto& game_npc : npcs) {
        if (!game_npc->IsAlive()) {
          continue;
        }

        const NPCStats& stats = NPCStatsTable::GetStats(game_npc->GetType());
        int movement_distance = stats.movement_distance;
        int kill_distance = stats.kill_distance;

        int angle = angle_dis(gen);
        double rad = angle * M_PI / 180.0;

        int new_x = game_npc->GetX() + static_cast<int>(movement_distance * std::cos(rad));
        int new_y = game_npc->GetY() + static_cast<int>(movement_distance * std::sin(rad));

        game_npc->SetPosition(new_x, new_y);

        for (auto& other : npcs) {
          if (other->GetId() != game_npc->GetId() && other->IsAlive()) {
            double dx = game_npc->GetX() - other->GetX();
            double dy = game_npc->GetY() - other->GetY();
            double dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= kill_distance) {
              AddFightTask(game_npc, other);
            }
          }
        }
      }
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(500));
  }
}

void ThreadedGameManager::FightThread() {
  while (IsGameRunning()) {
    FightTask task(nullptr, nullptr);

    {
      std::lock_guard<std::mutex> lock(fight_queue_mutex);
      if (!fight_queue.empty()) {
        task = fight_queue.front();
        fight_queue.pop();
      }
    }

    if (task.attacker && task.defender) {
      ResolveNPCBattle(task.attacker, task.defender);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
  }
}

void ThreadedGameManager::MainThread() {
  while (IsGameRunning()) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    PrintMap();
  }
  Stop();
  PrintSurvivors();
}

void ThreadedGameManager::AddFightTask(const std::shared_ptr<GameNPC>& attacker,
                                       const std::shared_ptr<GameNPC>& defender) {
  std::lock_guard<std::mutex> lock(fight_queue_mutex);
  fight_queue.push(FightTask(attacker, defender));
}

bool ThreadedGameManager::ResolveNPCBattle(const std::shared_ptr<GameNPC>& attacker,
                                           const std::shared_ptr<GameNPC>& defender) {
  if (!attacker->IsAlive() || !defender->IsAlive()) {
    return false;
  }

  int attack_roll = DiceRoll();
  int defense_roll = DiceRoll();

  bool dice_wins = attack_roll > defense_roll;

  bool can_kill = false;
  if (defender->GetOldNPC()) {
    auto visitor = std::make_shared<FightVisitor>(attacker->GetOldNPC());
    can_kill = defender->GetOldNPC()->Accept(visitor);
  }

  bool attacker_wins = dice_wins && can_kill;

  if (attacker_wins) {
    {
      std::lock_guard<std::shared_mutex> lock(npcs_mutex);
      defender->Kill();
    }

    attacker->NotifyFight(defender, true);
  }

  return attacker_wins;
}

void ThreadedGameManager::PrintMap() const {
  std::shared_lock<std::shared_mutex> lock(npcs_mutex);
  std::lock_guard<std::mutex> cout_lock(cout_mutex);

  std::vector<std::vector<char>> map(MAP_SIZE, std::vector<char>(MAP_SIZE, '.'));

  int alive_count = 0;
  for (const auto& npc : npcs) {
    if (npc->IsAlive() && npc->GetX() >= 0 && npc->GetX() < MAP_SIZE && npc->GetY() >= 0 &&
        npc->GetY() < MAP_SIZE) {
      char symbol = '?';
      std::string type = npc->GetType();

      if (type == "WanderingKnight") {
        symbol = 'K';
      } else if (type == "Squirrel") {
        symbol = 'S';
      } else if (type == "Pegasus") {
        symbol = 'P';
      } else if (type == "Bear") {
        symbol = 'B';
      } else if (type == "Werewolf") {
        symbol = 'W';
      } else if (type == "Rogue") {
        symbol = 'R';
      }

      map[npc->GetY()][npc->GetX()] = symbol;
      alive_count++;
    }
  }

  std::cout << "\n===================================================" << std::endl;
  std::cout << "= Карта " << MAP_SIZE << "x" << MAP_SIZE << " = Живых: " << std::setw(3)
            << alive_count << " = Мертвых: " << std::setw(3) << (INITIAL_NPCS - alive_count) << " ="
            << std::endl;
  std::cout << "===================================================" << std::endl;

  for (int i = 0; i < MAP_SIZE; ++i) {
    std::cout << "| ";
    for (int j = 0; j < MAP_SIZE; ++j) {
      std::cout << map[i][j];
    }
    std::cout << " |" << std::endl;
  }

  std::cout << "==================================================================================="
               "======================\n"
            << std::endl;
}

void ThreadedGameManager::PrintSurvivors() const {
  std::shared_lock<std::shared_mutex> lock(npcs_mutex);
  std::lock_guard<std::mutex> cout_lock(cout_mutex);

  std::cout << "\n\n================================================" << std::endl;
  std::cout << "=                ИГРА ЗАВЕРШЕНА               =" << std::endl;
  std::cout << "================================================\n" << std::endl;

  std::vector<std::shared_ptr<GameNPC>> survivors;
  for (const auto& npc : npcs) {
    if (npc->IsAlive()) {
      survivors.push_back(npc);
    }
  }

  std::cout << "ВЫЖИВШИЕ NPC (" << survivors.size() << " из " << INITIAL_NPCS << "):\n"
            << std::endl;

  std::sort(survivors.begin(), survivors.end(),
            [](const std::shared_ptr<GameNPC>& a, const std::shared_ptr<GameNPC>& b) {
              return a->GetType() < b->GetType();
            });

  std::string current_type;
  int count = 0;

  for (const auto& npc : survivors) {
    if (npc->GetType() != current_type) {
      if (!current_type.empty()) {
        std::cout << std::endl;
      }
      current_type = npc->GetType();
      count = 0;
      std::cout << "  [" << npc->GetType() << "] ";
    }
    std::cout << npc->GetName() << " (" << npc->GetX() << "," << npc->GetY() << ") ";
    count++;
    if (count % 3 == 0 && count > 0)
      std::cout << "\n           ";
  }

  std::cout << "\n\n=================================================\n" << std::endl;
}
