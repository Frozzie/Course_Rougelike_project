
#pragma once

#include <string>
#include "game_struct.hpp"

void InitLeaderBoard(GameState& gameState);

void DisplayLeaderBoardPause(GameState& gameState, sf::RenderWindow* window, int num);

void AddSingleName(GameState& gameState, std::string str, int score);