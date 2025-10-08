#ifndef PLAYER_H
#define PLAYER_H

#include "Player.h"
#include <string>

class Player {
private:
  std::string name;
  bool turn;

public:
  Player();
  Player(const std::string &name, bool turn = false);

  std::string getName() const;
  bool getTurn() const;

  void setName(const std::string &newName);
  void setTurn(bool t);

  void giveTurn();
  void endTurn();
};

#endif // PLAYER_H
