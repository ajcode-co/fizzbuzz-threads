#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Renderer.h"
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>


class Game {
private:
  Renderer renderer;
  int divisible_number_1;
  int divisible_number_2;
  std::vector<Player> players;
  unsigned int turnIndex = 0;
  unsigned int concurrent_threads;
  void runLoop();
  std::string fizzBuzz(int number) const;
  void playParallelRange(int from, int to);
  
  public:
  Game();
  Game(int num1, int num2);
  void start();
  void addPlayer(const Player &p);
  void print(const std::string &s);
  
  //Setters
  void setDivisibleNumbers(std::pair<int, int> nums);
  void setPlayersFrom(const std::vector<std::string> &names);
};

#endif // GAME_H
