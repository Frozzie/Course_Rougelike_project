/** @file: init_game.cpp  */


#include "game_struct.hpp"
#include "init_game.hpp"
#include "Audio_handler.hpp"
#include "player.hpp"
#include "apples.hpp"
#include "text.hpp"
#include "Rocks.hpp"
#include "LeaderBoard.hpp"
#include "Settings.hpp"

void InitGame (GameState &gameState)
{
	gameState.state = STATE_MENUE;
	gameState.previousState = STATE_GAME;
	gameState.isGameFinished = false;
	gameState.mainMenueSelection = 1;

	initPlayer(gameState.player);
	generate_apples(gameState);
	init_rocks(gameState.rocks, gameState.rock_num);
	generate_rocks(gameState);
	SoundInit(gameState);
	GenRandomScores(gameState);
	initText(gameState);
	InitLeaderBoard(gameState);
	init_settings(gameState);
}

void GenRandomScores(GameState& gameState)
{
	gameState.scores[1].score = rand() % MAX_SCORE;
	gameState.scores[2].score = rand() % MAX_SCORE;
	gameState.scores[3].score = rand() % MAX_SCORE;
}