
#include "game_struct.hpp"
#include "reset_game.hpp"
#include "init_game.hpp"
#include "apples.hpp"
#include "text.hpp"
#include "rocks.hpp"

// Make modes be in a simpler, linear fascion
void resetGame(GameState& gameState, sf::RenderWindow* window)
{
	gameState.player.score = 0;
	gameState.player_score_text.setString(std::to_string(gameState.player.score));

	gameState.current_mode_text.setString("Current modes: " + std::to_string(gameState.gameMode));

	gameState.player.body[0].position.x = 150.f;
	gameState.player.body[0].position.y = 100.f;
	gameState.player.body[1].position.x = 100.f;
	gameState.player.body[1].position.y = 100.f;

	gameState.player.body[0].direction = PlayerDirection::Right;
	gameState.player.body[0].sprite->setRotation(0.f);
	gameState.player.body[0].last_direction = PlayerDirection::Right;

	gameState.player.body[1].direction = PlayerDirection::Right;
	gameState.player.body[1].sprite->setRotation(0.f);
	gameState.player.body[1].last_direction = PlayerDirection::Right;

	gameState.player.size = 1;

	gameState.player.speed = INITIAL_SPEED;

	gameState.player.body[0].sprite->setPosition(gameState.player.body[0].position.x, gameState.player.body[0].position.y);
	gameState.player.body[1].sprite->setPosition(gameState.player.body[1].position.x, gameState.player.body[1].position.y);

	// Regenerate apples
	regenerate_apples(gameState);
	generate_rocks(gameState);
}