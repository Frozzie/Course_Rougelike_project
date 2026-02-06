/** @file: init_game.cpp  */


#include "game_struct.hpp"
#include "collide_detect.hpp"

bool collideDetect(GameState& gameState)
{
	bool ret = false;
	// Handling player collisions
		// Check screen borders collision
	if (gameState.player.body[0].position.x < 100.f 
		|| gameState.player.body[0].position.x > gameState.player.speed * PLAY_AREA_WIDTH + 99.f 
		|| gameState.player.body[0].position.y < 100.f 
		|| gameState.player.body[0].position.y > gameState.player.speed * PLAY_AREA_HEIGHT + 99.f)
	{
		// Reset with a pause
		ret = true;

		if (gameState.settings_sound_toggle)
		{
			gameState.deathSound.play();
		}
	}

	// Collide detector for apples
	for (int i = 0; i < gameState.apple_num; ++i)
	{
		if (!gameState.apples[i].isAppleEaten)
		{
			if (gameState.player.body[0].position.x == gameState.apples[i].position.x 
				&& gameState.player.body[0].position.y == gameState.apples[i].position.y)
			{
				//gameState.player.apple_eaten = true;

				gameState.player.size++;

				gameState.player.body[gameState.player.size].sprite = gameState.player.body[gameState.player.size - 1].sprite;

				gameState.apples[i].isAppleEaten = true;

				if (gameState.settings_sound_toggle)
				{
					gameState.eatSound.play();
				}

				gameState.player.score += 1 + 1 * gameState.gameMode;

				gameState.player_score_text.setString(std::to_string(gameState.player.score));

				gameState.scores[0].text.setString(("Player: " + std::to_string(gameState.player.score)));
			}
		}
	}

	for (int i = 0; i < gameState.rock_num; ++i)
	{
		if (gameState.player.body[0].position.x == gameState.rocks[i].position.x
			&& gameState.player.body[0].position.y == gameState.rocks[i].position.y)
		{
			ret = true;

			if (gameState.settings_sound_toggle)
			{
				gameState.deathSound.play();
			}
		}
	}

	// Collide detector for player body WIP
	for (int i = 1; i <= gameState.player.size; i++)
	{
		if (gameState.player.body[0].position.x == gameState.player.body[i].position.x 
			&& gameState.player.body[0].position.y == gameState.player.body[i].position.y)
		{
			ret = true;

			if (gameState.settings_sound_toggle)
			{
				gameState.deathSound.play();
			}
		}
	}
	return ret;
}
