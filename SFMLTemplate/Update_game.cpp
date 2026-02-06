
#include "game_struct.hpp"
#include "Update_game.hpp"
#include "draw_game.hpp"
#include "player.hpp"

void UpdateGame(GameState& gameState, sf::RenderWindow* window)
{
	// Update game state
	if (!gameState.isGameFinished)
	{
		drawPlayerHead(&gameState.player.body[0], window);

		if (gameState.player.body[0].last_direction != gameState.player.body[0].direction)
		{
			gameState.player.body[0].last_direction = gameState.player.body[0].direction;
		}

		// Update player position
		if (!gameState.state == STATE_RESET)
		{
			switch (gameState.player.body[0].direction)
			{
			case PlayerDirection::Right:
			{
				gameState.player.body[0].position.x += gameState.player.speed;
				break;
			}
			case PlayerDirection::Up:
			{
				gameState.player.body[0].position.y -= gameState.player.speed;
				break;
			}
			case PlayerDirection::Left:
			{
				gameState.player.body[0].position.x -= gameState.player.speed;
				break;
			}
			case PlayerDirection::Down:
			{
				gameState.player.body[0].position.y += gameState.player.speed;
				break;
			}
			}
		}
	}
}