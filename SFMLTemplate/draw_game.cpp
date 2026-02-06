
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "apples.hpp"
#include "player.hpp"

void drawGame(GameState& gameState, sf::RenderWindow* window)
{
	// Draw everything
	window->clear();

	gameState.player.Spr_head.setPosition(gameState.player.body[0].position.x, gameState.player.body[0].position.y);
	//window->draw(gameState.player.sprite);
	
	setSpriteSize(gameState.player.Spr_head, PLAYER_SIZE, PLAYER_SIZE);
	drawPlayer(gameState.player, window);

	for (int i = 0; i < gameState.apple_num; ++i)
	{
		if (!gameState.apples[i].isAppleEaten)
		{
			gameState.apples[i].sprite.setPosition(gameState.apples[i].position.x, gameState.apples[i].position.y);
			window->draw(gameState.apples[i].sprite);
		}
	}
	
	for (int i = 0; i < gameState.rock_num; ++i)
	{
		gameState.rocks[i].sprite.setPosition(gameState.rocks[i].position.x, gameState.rocks[i].position.y);
		window->draw(gameState.rocks[i].sprite);
	}
	//window->display();
	if (gameState.state == STATE_RESET)
	{
		window->clear();
	}

	regenerate_apples(gameState);
	
	window->draw(gameState.player_score_text);
	window->draw(gameState.current_mode_text);
}

void setSpriteSize(sf::Sprite& sprite, float width, float height)
{
	sf::FloatRect spriteRect = sprite.getLocalBounds();
	sf::Vector2f scale = { width / spriteRect.width, height / spriteRect.height };
	sprite.setScale(scale);
}

