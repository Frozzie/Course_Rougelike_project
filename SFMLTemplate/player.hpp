#pragma once

void initPlayer(Player& player);

//void playerBodyManager(Player& p, Player_body& p_body);

void drawTail(Player p, sf::RenderWindow* window);

void drawBody(Player p, int n, sf::RenderWindow* window);

void moveBody(GameState& gameState, sf::RenderWindow* window);

void drawPlayerHead(struct Player_body* body, sf::RenderWindow* window);

void drawPlayer(Player& p, sf::RenderWindow* window);