
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "apples.hpp"

void generate_apples(GameState& gamestate)
{
	for (int i = 0; i < gamestate.apple_num; ++i)
	{
		bool flag = false;

		gamestate.apples[i].isAppleEaten = false;

		do
		{
			flag = false;

			gamestate.apples[i].position.x = (rand() % PLAY_AREA_WIDTH) * INITIAL_SPEED + 100.f;
			gamestate.apples[i].position.y = (rand() % PLAY_AREA_HEIGHT) * INITIAL_SPEED + 100.f;
			for (int j = 0; j < i; j++)
			{
				if (gamestate.apples[i].position.x == gamestate.apples[j].position.x && gamestate.apples[i].position.y == gamestate.apples[j].position.y)
				{
					flag = true;
					break;
				}
			}
			if (!flag)
			{
				for (int q = 0; q <= gamestate.player.size; q++)
				{
					if (gamestate.apples[i].position.x == gamestate.player.body[q].position.x && gamestate.apples[i].position.y == gamestate.player.body[q].position.y)
					{
						flag = true;
						break;
					}
				}
			}
			if (!flag)
			{
				for (int q = 0; q <= gamestate.rock_num; q++)
				{
					if (gamestate.rocks[q].position.x == gamestate.apples[i].position.x && gamestate.rocks[q].position.y == gamestate.apples[i].position.y)
					{
						flag = true;
						break;
					}
				}
			}
		} while (flag);

		gamestate.apples[i].texture.loadFromFile(resources_path + "Apple.png");

		gamestate.apples[i].sprite.setTexture(gamestate.apples[i].texture);

		sf::Vector2u size = gamestate.apples[i].texture.getSize();

		gamestate.apples[i].sprite.setOrigin(size.x / 2, size.y / 2);

		setSpriteSize(gamestate.apples[i].sprite, APPLE_SIZE, APPLE_SIZE);

		gamestate.apples[i].sprite.setPosition(gamestate.apples[i].position.x, gamestate.apples[i].position.y);
	}
}

void regenerate_apples(GameState& gamestate)
{
	for (int i = 0; i < gamestate.apple_num; i++)
	{
		if (gamestate.apples[i].isAppleEaten)
		{
			bool flag = false;

			gamestate.apples[i].isAppleEaten = false;

			do
			{
				flag = false;

				gamestate.apples[i].position.x = (rand() % PLAY_AREA_WIDTH) * INITIAL_SPEED + 100.f;
				gamestate.apples[i].position.y = (rand() % PLAY_AREA_HEIGHT) * INITIAL_SPEED + 100.f;

				for (int j = 0; j < gamestate.apple_num; j++)
				{
					if (j != i)
					{
						if (gamestate.apples[i].position.x == gamestate.apples[j].position.x && gamestate.apples[i].position.y == gamestate.apples[j].position.y)
						{
							flag = true;
							break;
						}
					}
				}
				if (!flag)
				{
					for (int q = 0; q <= gamestate.player.size; q++)
					{
						if (gamestate.apples[i].position.x == gamestate.player.body[q].position.x && gamestate.apples[i].position.y == gamestate.player.body[q].position.y)
						{
							flag = true;
							break;
						}
					}
				}
				if (!flag)
				{
					for (int q = 0; q <= gamestate.rock_num; q++)
					{
						if (gamestate.rocks[q].position.x == gamestate.apples[i].position.x && gamestate.rocks[q].position.y == gamestate.apples[i].position.y)
						{
							flag = true;
							break;
						}
					}
				}

			} while (flag);

			gamestate.apples[i].sprite.setPosition(gamestate.apples[i].position.x, gamestate.apples[i].position.y);
		}
	}
}
