// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Engine.h"
#include "Logger.h"
#include "ResourceSystem.h"
#include "DeveloperLevel.h"
#include "Matrix2D.h"

using namespace XYZRoguelike;

int main()
{
	XYZEngine::RenderSystem::Instance()->SetMainWindow(new sf::RenderWindow(sf::VideoMode(1280, 720), "XYZRoguelike"));

	//XYZEngine::ResourceSystem::Instance()->LoadTexture("ball", "Resources/Textures/ball.png");

	if (ResourceSystem::Instance()->LoadTextureMap("player", "Resources/TextureMaps/Player.png", { 48, 63 }, 4, false) == -1)
	{
		LOG_ERROR("Failed to load player texture.");
	}

	if (ResourceSystem::Instance()->LoadTextureMap("enemy", "Resources/TextureMaps/Enemy.png", { 48, 63 }, 4, false) == -1)
	{
		LOG_ERROR("Failed to load player texture.");
	}

	if (ResourceSystem::Instance()->LoadTextureMap("level_floors", "Resources/TextureMaps/Floor.png", { 16, 16 }, 49, false) == -1)
	{
		LOG_ERROR("Failed to load player texture.");
	}

	if (ResourceSystem::Instance()->LoadTextureMap("level_walls", "Resources/TextureMaps/Wall.png", { 16, 16 }, 48, false) == -1)
	{
		LOG_ERROR("Failed to load player texture.");
	}

	if (ResourceSystem::Instance()->LoadSound("music", "Resources/Sounds/SnakeMove.wav") == -1)
	{
		LOG_ERROR("Failed to load player texture.");
	}

	auto developerLevel = std::make_shared<DeveloperLevel>();
	developerLevel->Start();

	XYZEngine::Engine::Instance()->Run();

	return 0;
}
