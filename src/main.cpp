#include "threaded_game_manager.hpp"
#include "observers.hpp"

int main() {
  ThreadedGameManager game;

  auto console_obs = ConsoleObserver::get();
  game.AddObserver(console_obs);

  auto file_obs = std::make_shared<FileObserver>("battle_log.txt");
  game.AddObserver(file_obs);

  try {
    game.Initialize();
    game.Run();

  } catch (const std::exception& e) {
    std::cerr << "Ошибка: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
