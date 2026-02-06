
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "player.hpp"
#include "update_game.hpp"

void init_settings(GameState& gameState)
{
	assert(gameState.checkmark_texture.loadFromFile(resources_path + "Checkmark.png"));
	gameState.checkmark_sprite.setTexture(gameState.checkmark_texture);
	gameState.checkmark_sprite.setScale(0.15f, 0.15f);
}

void display_checkmark(GameState& gameState, sf::RenderWindow* window, bool sound, bool music)
{
	if (sound)
	{
		gameState.checkmark_sprite.setPosition(SCREEN_WIDTH / 2 + 50.f, SCREEN_HEIGHT / 8 + 90.f);
		window->draw(gameState.checkmark_sprite);
	}
	
	if (music)
	{
		gameState.checkmark_sprite.setPosition(SCREEN_WIDTH / 2 + 50.f, SCREEN_HEIGHT / 8 + 170.f);
		window->draw(gameState.checkmark_sprite);
	}
}