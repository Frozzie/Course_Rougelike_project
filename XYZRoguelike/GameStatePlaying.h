#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "GameStateData.h"
#include "LevelLoader.h"
#include "IObserver.h"

#include <unordered_map>

namespace XYZRoguelike
{
	class Game;
	class Block;
	class BlockFactory;

	enum class BonusType
	{
		BiggerPlatform,
		SlowBall,

		Count
	};

	class GameStatePlayingData : public GameStateData, public std::enable_shared_from_this<GameStatePlayingData>
	{
	public:
		void Init() override;
		void HandleWindowEvent(const sf::Event& event) override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;
		void LoadNextLevel();

	private:

		// Resources
		sf::Texture appleTexture;
		sf::Texture rockTexture;
		sf::Font font;
		sf::SoundBuffer eatAppleSoundBuffer;
		sf::SoundBuffer gameOverSoundBuffer;
		sf::SoundBuffer bonusSoundBuffer;

		// Game data
		// std::vector<std::shared_ptr<GameObject>> gameObjects;
	

		// UI data
		sf::Text scoreText;
		sf::Text inputHintText;
		sf::RectangleShape background;

		// Sounds
		sf::Sound gameOverSound;
		sf::Sound bonusSound;

		//Levels
		LevelLoader levelLoder;
		int currentLevel = 0;

	};
}
