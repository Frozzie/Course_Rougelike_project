
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "player.hpp"
#include "update_game.hpp"

void initPlayer(Player& player)
{
	player.body[0].position = {150.f, 100.f};
	player.body[player.size].position = { 100.f, 100.f };
	player.speed = INITIAL_SPEED;
	player.body[0].direction = PlayerDirection::Right; // 0 - Right, 1 - Up, 2 - Left, 3 - Down
	player.body[player.size].direction = PlayerDirection::Right; // 0 - Right, 1 - Up, 2 - Left, 3 - Down

	// Init player body

	assert(player.Texture_head.loadFromFile(resources_path + "SnakeHead.png"));
	assert(player.Texture_tail.loadFromFile(resources_path + "SnakeTail.png"));
	assert(player.Texture_body_straight.loadFromFile(resources_path + "SnakeBody.png"));
	assert(player.Texture_body_L.loadFromFile(resources_path + "SnakeTurnL.png"));
	assert(player.Texture_body_R.loadFromFile(resources_path + "SnakeTurnR.png"));

	player.Spr_head.setTexture(player.Texture_head);
	player.Spr_tail.setTexture(player.Texture_tail);
	player.Spr_body_straight.setTexture(player.Texture_body_straight);
	player.Spr_body_L.setTexture(player.Texture_body_L);
	player.Spr_body_R.setTexture(player.Texture_body_R);

	sf::Vector2u size1 = player.Texture_head.getSize();
	player.Spr_head.setOrigin(size1.x / 2, size1.y / 2);
	setSpriteSize(player.Spr_head, PLAYER_SIZE, PLAYER_SIZE);

	sf::Vector2u size2 = player.Texture_tail.getSize();
	player.Spr_tail.setOrigin(size2.x / 2, size2.y / 2);
	setSpriteSize(player.Spr_tail, PLAYER_SIZE, PLAYER_SIZE);

	sf::Vector2u size3 = player.Texture_body_straight.getSize();
	player.Spr_body_straight.setOrigin(size1.x / 2, size1.y / 2);
	setSpriteSize(player.Spr_body_straight, PLAYER_SIZE, PLAYER_SIZE);

	sf::Vector2u size4 = player.Texture_body_L.getSize();
	player.Spr_body_L.setOrigin(size1.x / 2, size1.y / 2);
	setSpriteSize(player.Spr_body_L, PLAYER_SIZE, PLAYER_SIZE);

	sf::Vector2u size5 = player.Texture_body_R.getSize();
	player.Spr_body_R.setOrigin(size1.x / 2, size1.y / 2);
	setSpriteSize(player.Spr_body_R, PLAYER_SIZE, PLAYER_SIZE);

	player.body[0].sprite = &player.Spr_head;
	player.body[player.size].sprite = &player.Spr_tail;
}

void drawPlayerHead(struct Player_body* body, sf::RenderWindow* window)
{
	bool flag = true;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && body->last_direction != PlayerDirection::Left)
	{
		body->direction = PlayerDirection::Right;
		body->sprite->setRotation(0.f);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && body->last_direction != PlayerDirection::Down)
	{
		body->direction = PlayerDirection::Up;
		body->sprite->setRotation(270.f);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && body->last_direction != PlayerDirection::Right)
	{
		body->direction = PlayerDirection::Left;
		body->sprite->setRotation(180.f);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && body->last_direction != PlayerDirection::Up)
	{
		body->direction = PlayerDirection::Down;
		body->sprite->setRotation(90.f);
	}

	window->draw(*body->sprite);
}

void drawTail(Player p, sf::RenderWindow* window)
{
	sf::Vector2f scale = p.Spr_tail.getScale();

	if (p.body[p.size].direction == PlayerDirection::Right)
	{
		p.body[p.size].sprite->setRotation(0.f);
	}
	else if (p.body[p.size].direction == PlayerDirection::Up)
	{
		p.body[p.size].sprite->setRotation(270.f);
	}
	else if (p.body[p.size].direction == PlayerDirection::Left)
	{
		scale.y -= scale.y * 2;
		p.body[p.size].sprite->setRotation(180.f);
	}
	else if (p.body[p.size].direction == PlayerDirection::Down)
	{
		p.body[p.size].sprite->setRotation(90.f);
	}
	
	p.Spr_tail.setPosition(p.body[p.size].position.x, p.body[p.size].position.y);
	p.Spr_tail.setScale(scale);
	window->draw(p.Spr_tail);

}

void drawBody(Player p, int n, sf::RenderWindow* window)
{
	sf::Vector2f scale = p.body[n].sprite->getScale();
	p.body[n].sprite->setScale(scale);
	p.body[n].sprite = &p.Spr_body_straight;

	if (p.body[n].last_direction == p.body[n].direction)
	{
		if (p.body[n].direction == PlayerDirection::Right)
		{
			p.body[n].sprite->setRotation(0.f);
		}
		else if (p.body[n].direction == PlayerDirection::Up)
		{
			p.body[n].sprite->setRotation(270.f);
		}
		else if (p.body[n].direction == PlayerDirection::Left)
		{
			scale.y -= scale.y * 2;
			p.body[n].sprite->setRotation(180.f);
		}
		else if (p.body[n].direction == PlayerDirection::Down)
		{
			p.body[n].sprite->setRotation(90.f);
		}
	}
	else
	{
		// <= LEFT, RIGHT =>
		if (p.body[n].last_direction == PlayerDirection::Down && p.body[n].direction == PlayerDirection::Right)
		{
			p.body[n].sprite = &p.Spr_body_R;
			p.body[n].sprite->setRotation(270.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Down && p.body[n].direction == PlayerDirection::Left) 
		{
			p.body[n].sprite = &p.Spr_body_L;
			p.body[n].sprite->setRotation(90.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Left && p.body[n].direction == PlayerDirection::Up)
		{
			p.body[n].sprite = &p.Spr_body_L;
			p.body[n].sprite->setRotation(180.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Left && p.body[n].direction == PlayerDirection::Down)
		{
			p.body[n].sprite = &p.Spr_body_R;
			p.body[n].sprite->setRotation(0.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Right && p.body[n].direction == PlayerDirection::Up)
		{
			p.body[n].sprite = &p.Spr_body_L;
			p.body[n].sprite->setRotation(90.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Right && p.body[n].direction == PlayerDirection::Down)
		{
			p.body[n].sprite = &p.Spr_body_R;
			p.body[n].sprite->setRotation(90.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Up && p.body[n].direction == PlayerDirection::Right)
		{
			p.body[n].sprite = &p.Spr_body_R;
			p.body[n].sprite->setRotation(0.f);
		}
		else if (p.body[n].last_direction == PlayerDirection::Up && p.body[n].direction == PlayerDirection::Left)
		{
			p.body[n].sprite = &p.Spr_body_R;
			scale.y -= scale.y * 2;
			p.body[n].sprite->setRotation(180.f);
		}
	}

	p.body[n].sprite->setPosition(p.body[n].position.x, p.body[n].position.y);
	p.body[n].sprite->setScale(scale);
	window->draw(*p.body[n].sprite);
}

void moveBody(GameState& gameState, sf::RenderWindow* window)
{
	int cur_pos_x = gameState.player.body[0].position.x;
	int cur_pos_y = gameState.player.body[0].position.y;

	int next_pos_x;
	int next_pos_y;

	PlayerDirection cur_direction = gameState.player.body[0].direction;
	PlayerDirection cur_last_direction = gameState.player.body[0].last_direction;

	PlayerDirection next_direction;
	PlayerDirection next_last_direction;
	
	UpdateGame(gameState, window);

	for (int i = 1; i <= gameState.player.size + 1; i++)
	{
		next_direction = gameState.player.body[i].direction;

		if (i != 1)
		{
			cur_pos_x = next_pos_x;
			cur_pos_y = next_pos_y;

			cur_direction = cur_last_direction;
			cur_last_direction = next_direction;
		}
		
		next_pos_x = gameState.player.body[i].position.x;
		next_pos_y = gameState.player.body[i].position.y;
		
		gameState.player.body[i].position.x = cur_pos_x;
		gameState.player.body[i].position.y = cur_pos_y;
		gameState.player.body[i].direction = cur_direction;
		gameState.player.body[i].last_direction = cur_last_direction;
		gameState.player.body[i].draw = true;
	}
}

void drawPlayer(Player& p, sf::RenderWindow* window)
{
	for (int i = 0; i <= p.size; i++)
	{
		/*if (p.body[i].draw)
		{*/
			if (i == 0)
			{
				drawPlayerHead(&p.body[0], window);
			}
			else if (i != p.size)
			{
				drawBody(p, i, window);
			}
			else
			{
				drawTail(p, window);
				
			}
		//}
	}
}
