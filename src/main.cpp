#include "Game.h"
#include "Player.h"
#include <iostream>

static void clear_stdin_line() {
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
  Game game;

  game.print("=== FizzBuzz ===\n");
  game.print("1) Default (pre-defined players and dividers (3,5))\n");
  game.print("2) Custom (set names and dividers)\n");
  game.print("Select option [1-2]: ");

  int opt = 0;
  if (!(std::cin >> opt)) {
    std::cerr << "Incorrect input.\n";
    return 1;
  }
  clear_stdin_line();

  if (opt == 1) {
    game.addPlayer(Player("Abdul"));
    game.addPlayer(Player("Bart"));
    game.addPlayer(Player("Claudia"));
    game.addPlayer(Player("Divya"));
    game.print("Fizzbuzz. Press Ctrl+C to exit.\n");
    game.start();
  } else if (opt == 2) {
    int nPlayers = 0;
    game.print("How many players? ");
    if (!(std::cin >> nPlayers) || nPlayers <= 0) {
      std::cerr << "Invalid option.\n";
      return 1;
    }
    clear_stdin_line();

    std::vector<std::string> names;
    names.reserve(static_cast<size_t>(nPlayers));

    for (int i = 0; i < nPlayers; ++i) {
      std::string name;
      game.print("Name player " + std::to_string(i + 1) + ": ");
      std::getline(std::cin, name);
      if (name.empty()) {
        name = "Player " + std::to_string(i + 1);
      }
      names.push_back(name);
    }

    int a = 3, b = 5;
    bool valid_dividers = false;
    while (!valid_dividers) {
      game.print("Divider A (default 3): ");
      if (!(std::cin >> a)) {
        std::cin.clear();
        a = 3;
      }
      clear_stdin_line();

      game.print("Divider B (default 5): ");
      if (!(std::cin >> b)) {
        std::cin.clear();
        b = 5;
      }
      if (a == 0 || b == 0) {
        game.print("Dividers must be non-zero.\n");
      } else if (a == b) {
        game.print("Dividers must be non-equal.\n");
      } else {
        valid_dividers = true;
      }
    }
    clear_stdin_line();
    game.setPlayersFrom(names);
    game.setDivisibleNumbers({a, b});
    game.print("FizzBuzz CUSTOM (" + std::to_string(a) + "," +
               std::to_string(b) + "). Press Ctrl+C to exit.\n");
  } else {
    std::cerr << "Incorrect option.\n";
    return 1;
  }
  game.start();
  return 0;
}