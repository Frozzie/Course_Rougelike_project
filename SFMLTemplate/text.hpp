#pragma once

void initText(GameState& gameState);

void DisplayTextSettings(GameState& gameState, sf::RenderWindow* window);

void TextSelect(GameState& gameState);

void DisplayTextPause(GameState& gameState, sf::RenderWindow* window);

void DisplayTextScoreQuestion(GameState& gameState, sf::RenderWindow* window);

void DisplayTextScoreInput(GameState& gameState, sf::RenderWindow* window);

void DisplayLeaderBoard(GameState& gameState, sf::RenderWindow* window);

void DisplayTextMenue(GameState& gameState, sf::RenderWindow* window);

void sortScoreTable(scoreBoard **array, int array_size);