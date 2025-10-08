#include "Game.h"

Game::Game() : divisible_number_1(3), divisible_number_2(5) {
  int hw = std::thread::hardware_concurrency();
  concurrent_threads = hw ? hw : 2;
}

Game::Game(int num1, int num2)
    : divisible_number_1(num1), divisible_number_2(num2) {
  int hw = std::thread::hardware_concurrency();
  concurrent_threads = hw ? hw : 2;
}

void Game::runLoop() {
  int current = 1;
  const int CHUNK = concurrent_threads;
  while (true) {
    playParallelRange(current, current + CHUNK - 1);
    current += CHUNK;
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
  }
}

std::string Game::fizzBuzz(int n) const {
  bool byA = (n % divisible_number_1 == 0);
  bool byB = (n % divisible_number_2 == 0);
  if (byA && byB)
    return "fizzbuzz";
  if (byA)
    return "fizz";
  if (byB)
    return "buzz";
  return std::to_string(n);
}

void Game::playParallelRange(int from, int to) {
  if (to < from)
    return;
  const int N = to - from + 1;

  std::vector<std::string> out(N);
  std::atomic<int> nextJob{0};
  std::mutex m;

  auto worker = [&]() {
    while (true) {
      int k = nextJob.fetch_add(1);
      if (k >= N)
        break;
      std::string s = fizzBuzz(from + k);
      {
        std::lock_guard<std::mutex> lk(m);
        out[k] = std::move(s);
      }
    }
  };

  std::vector<std::thread> pool;
  pool.reserve(concurrent_threads);
  for (unsigned t = 0; t < concurrent_threads; ++t)
    pool.emplace_back(worker);
  for (auto &th : pool)
    th.join();
  for (int k = 0; k < N; ++k) {
    if (!players.empty()) {
      players[turnIndex].setTurn(false);
      Player &pj = players[turnIndex];
      pj.setTurn(true);
      renderer.print(pj.getName() + " says " + out[k]);
      turnIndex = (turnIndex + 1) % players.size();
    } else {
      renderer.print(out[k]);
    }
  }
}

void Game::start() {
  renderer.clear();
  
  if (!players.empty()) {
    for (std::size_t i = 0; i < players.size(); ++i)
    players[i].setTurn(i == turnIndex);
}
runLoop();
}

void Game::addPlayer(const Player &p) { players.push_back(p); }

void Game::print(const std::string &s) { renderer.print(s); }

void Game::setDivisibleNumbers(std::pair<int, int> nums) {
  if (nums.first == 0)
    nums.first = 3;
  if (nums.second == 0)
    nums.second = 5;
  divisible_number_1 = nums.first;
  divisible_number_2 = nums.second;
}

void Game::setPlayersFrom(const std::vector<std::string> &names) {
  players.clear();
  players.reserve(names.size());
  for (const auto &nm : names)
    players.emplace_back(nm, false);
  turnIndex = 0;
  if (!players.empty()) {
    for (std::size_t i = 0; i < players.size(); ++i)
      players[i].setTurn(i == turnIndex);
  }
}