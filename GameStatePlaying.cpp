
#include "GameStatePlaying.h"
#include "Application.h"
#include "Game.h"
#include "Text.h"
#include <assert.h>
#include <sstream>

namespace ArkanoidGame
{
	void GameStatePlayingData::Init()
	{	
		// Init game resources (terminate if error)
		assert(font.loadFromFile(FONTS_PATH + "Roboto-Regular.ttf"));
		assert(gameOverSoundBuffer.loadFromFile(SOUNDS_PATH + "Death.wav"));

		// Init background
		background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
		background.setPosition(0.f, 0.f);
		background.setFillColor(sf::Color(0, 0, 0));

		scoreText.setFont(font);
		scoreText.setCharacterSize(24);
		scoreText.setFillColor(sf::Color::Yellow);

		inputHintText.setFont(font);
		inputHintText.setCharacterSize(50);
		inputHintText.setFillColor(sf::Color::Red);
		inputHintText.setString("Not done.");
		inputHintText.setOrigin(GetTextOrigin(inputHintText, { 1.f, 0.f }));
		

		// Init sounds
		gameOverSound.setBuffer(gameOverSoundBuffer);
	}

	void GameStatePlayingData::HandleWindowEvent(const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				Application::Instance().GetGame().SwitchStateTo(GameStateType::MainMenu); //PushState(GameStateType::ExitDialog, false) - pause menue
			}
		}
	}

	void GameStatePlayingData::Update(float timeDelta)
	{
		
		//if (isGameFinished)
		//{
		//	gameOverSound.play();
		//	
		//	Game& game = Application::Instance().GetGame();

		//	// Find player in records table and update his score
		//	//game.UpdateRecord(PLAYER_NAME, numEatenApples);
		//	game.PushState(GameStateType::GameOver, false);
		//}

	}

	void GameStatePlayingData::Draw(sf::RenderWindow& window)
	{
		// Draw background
		window.draw(background);

		// Draw game objects

		scoreText.setOrigin(GetTextOrigin(scoreText, { 0.f, 0.f }));
		scoreText.setPosition(10.f, 10.f);
		window.draw(scoreText);

		sf::Vector2f viewSize = window.getView().getSize();
		inputHintText.setPosition(500.f, 200.f);
		window.draw(inputHintText);
	}
}
