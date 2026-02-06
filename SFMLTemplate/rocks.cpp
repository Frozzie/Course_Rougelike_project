
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "rocks.hpp"

void init_rocks(struct Rock* rocks, const int NUM)
{
	for (int i = 0; i < NUM; ++i)
	{
		rocks[i].position.x = rand() / (float)RAND_MAX * SCREEN_WIDTH;
		rocks[i].position.y = rand() / (float)RAND_MAX * SCREEN_HEIGHT;

		assert(rocks[i].texture.loadFromFile(resources_path + "Rock.png"));
		rocks[i].sprite.setTexture(rocks[i].texture);

		sf::Vector2u size = rocks[i].texture.getSize();
		rocks[i].sprite.setOrigin(size.x / 2, size.y / 2);

		setSpriteSize(rocks[i].sprite, ROCK_SIZE, ROCK_SIZE);

		rocks[i].sprite.setPosition(rocks[i].position.x, rocks[i].position.y);
	}
}

void generate_rocks(GameState &gamestate)
{
	for (int i = 0; i < gamestate.rock_num; ++i)
	{
		bool flag = false;
		gamestate.rocks[i].position.x = rand() / (float)RAND_MAX * SCREEN_WIDTH;
		gamestate.rocks[i].position.y = rand() / (float)RAND_MAX * SCREEN_HEIGHT;
		gamestate.rocks[i].sprite.setPosition(gamestate.rocks[i].position.x, gamestate.rocks[i].position.y);

		do
		{
			flag = false;

			gamestate.rocks[i].position.x = (rand() % PLAY_AREA_WIDTH) * INITIAL_SPEED + 100.f;
			gamestate.rocks[i].position.y = (rand() % PLAY_AREA_HEIGHT) * INITIAL_SPEED + 100.f;

			for (int j = 0; j < i; j++)
			{
				if (gamestate.rocks[i].position.x == gamestate.rocks[j].position.x && gamestate.rocks[i].position.y == gamestate.rocks[j].position.y)
				{
					flag = true;
					break;
				}
			}
			if (!flag)
			{
				for (int q = 0; q <= gamestate.player.size; q++)
				{
					if (gamestate.rocks[i].position.x == gamestate.player.body[q].position.x && gamestate.rocks[i].position.y == gamestate.player.body[q].position.y)
					{
						flag = true;
						break;
					}
				}
			}
			if (!flag)
			{
				for (int q = 0; q <= gamestate.apple_num; q++)
				{
					if (gamestate.rocks[i].position.x == gamestate.apples[q].position.x && gamestate.rocks[i].position.y == gamestate.apples[q].position.y)
					{
						flag = true;
						break;
					}
				}
			}
		} while (flag);
	}
}