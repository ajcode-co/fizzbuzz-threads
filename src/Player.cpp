#include "Player.h"

Player::Player() : name("Player"), turn(false) {}

Player::Player(const std::string &name, bool turn) : name(name), turn(turn) {}

std::string Player::getName() const { return name; }

bool Player::getTurn() const { return turn; }

void Player::setName(const std::string &newName) { name = newName; }

void Player::setTurn(bool t) { turn = t; }

void Player::giveTurn() { turn = true; }

void Player::endTurn() { turn = false; }