
#pragma once

#include <string>
#include "game_struct.hpp"

void init_settings(GameState& gameState);

void display_checkmark(GameState& gameState, sf::RenderWindow* window, bool sound, bool music);