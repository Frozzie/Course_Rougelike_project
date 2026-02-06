// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "game_struct.hpp"
#include "init_game.hpp"
#include "player.hpp"
#include "Update_game.hpp"
#include "collide_detect.hpp"
#include "draw_game.hpp"
#include "reset_game.hpp"
#include "text.hpp"
#include "LeaderBoard.hpp"
#include "Settings.hpp"

// Add a tail following the player
// Add a function that increases the player (snake) length
// Make it look okay

bool is_a_letter(uint32_t letter)
{
	return ('0' <= letter);
};

int main()
{
	int seed = (int)time(nullptr);
	srand(seed);

	bool pause_time = false;
	bool reset = true;
	
	// Init window
	sf::Event window_event;

	window_event.type = sf::Event::EventType::Closed;

	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Apples game");

	// Game initialization
	GameState gameState;
	InitGame(gameState);

	float speed = INITIAL_SPEED;
	PlayerDirection direction = PlayerDirection::Right;
	sf::RectangleShape playerShape;

	//Init game clocks
	sf::Clock gameClock;
	float currentTime = gameClock.getElapsedTime().asSeconds();
	float deltaTime;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	float waitingTime = 0;
	float waitTime;

	float music_clock = 0;
	float music_length = 13.f;

	float reset_length = 0.3f;

	int popup = 3; // 1 - main window, 2 - input name, 3 - question

	bool flag = true;
	bool just_got_to_screen = true;
	bool first_boot = true;
	bool toggle = true;
	
	// Main loop
	while (window.isOpen())
	{
		if (window.pollEvent(window_event))
		{
			if (window_event.type == sf::Event::EventType::Closed)
			{
				window.close();
			}
		}

		if (waitingTime > reset_length && just_got_to_screen)
		{
			just_got_to_screen = false;
		}

		switch (gameState.state)
		{
		case STATE_MENUE:
		{
			if (gameState.previousState != gameState.state)
			{
				gameState.previousState = gameState.state;

				waitingTime = 0;
				waitTime = 0.1f;
			}


			currentTime = gameClock.getElapsedTime().asSeconds();
			deltaTime = currentTime - lastTime;
			lastTime = currentTime;
			waitingTime += deltaTime;

			TextSelect(gameState);
			DisplayTextMenue(gameState, &window);

			if (gameState.mainMenueSelection == 1 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && !just_got_to_screen)
			{
				gameState.state = STATE_GAME;
				gameClock.restart();
				deltaTime = 0;
				lastTime = 0;
				waitingTime = 0;
				just_got_to_screen = true;

				if (gameState.settings_music_toggle)
				{
					gameState.music.play();
				}

				waitingTime = 0;
				waitTime = 1.f;

				if (!first_boot)
				{
					resetGame(gameState, &window);
				}

				first_boot = false;
				break;
			}

			if (gameState.mainMenueSelection == 2 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && !just_got_to_screen)
			{
				gameState.state = STATE_SETTINGS;
				just_got_to_screen = true;

				break;
			}

			if (gameState.mainMenueSelection == 3 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && !just_got_to_screen)
			{
				gameState.state = STATE_LEADERBOARD;
				just_got_to_screen = true;

				break;
			}

			if (gameState.mainMenueSelection == 4 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && !just_got_to_screen)
			{
				window.close();
				break;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && waitingTime >= waitTime)
			{
				if (gameState.mainMenueSelection < 4)
				{
					waitingTime = 0;
					gameState.mainMenueSelection += 1;
					just_got_to_screen = false;

					if (gameState.settings_sound_toggle)
					{
						gameState.menueSound.play();
					}
				}
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && waitingTime >= waitTime)
			{
				if (gameState.mainMenueSelection > 1)
				{
					waitingTime = 0;
					gameState.mainMenueSelection -= 1;
					just_got_to_screen = false;

					if (gameState.settings_sound_toggle)
					{
						gameState.menueSound.play();
					}
				}
			}

			window.display();

			break;
		}
		case STATE_GAME:
		{
			if (gameState.previousState != gameState.state)
			{
				gameState.previousState = gameState.state;
			}

			currentTime = gameClock.getElapsedTime().asSeconds();
			deltaTime = currentTime - lastTime;
			lastTime = currentTime;
			waitingTime += deltaTime;
			music_clock += deltaTime;

			if (music_clock >= music_length && gameState.settings_music_toggle)
			{
				gameState.music.play();
				music_clock = 0;
			}

			if (collideDetect(gameState))
			{
				gameState.music.stop();
				gameState.state = STATE_RESET;
				flag = true;
				break;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
			{
				gameState.state = STATE_RESET;
				flag = true;
				break;
			}

			if (waitingTime >= waitTime / gameState.gameMode)
			{
				moveBody(gameState, &window);

				if (gameState.settings_sound_toggle)
				{
					gameState.moveSound.play();
				}

				//UpdateGame(gameState, &window);
				waitingTime = 0;
			}

			drawGame(gameState, &window);

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
			{
				gameState.state = STATE_MENUE;
				gameState.music.stop();
				waitingTime = 0;
				break;
			}

			window.display();

			break;
		}
		case STATE_RESET:
		{
			if (gameState.previousState != gameState.state)
			{
				gameState.previousState = gameState.state;

				int spot_x = SCREEN_WIDTH / 2 - 50.f;

				gameState.scores[0].score = gameState.player.score;

				// set game table pointers for sorting
				for (int i = 0; i < 4; i++)
				{
					gameState.score_table[i] = &gameState.scores[i];
				}

				sortScoreTable(gameState.score_table, 4);

				waitingTime = 0;
				waitTime = 0.1f; 
			}

			const sf::Color clear = sf::Color::Black;

			sf::RectangleShape menue1;
			sf::Vector2f size1;
			sf::Vector2f pos1;
			sf::Color color1;

			pos1.x = SCREEN_HEIGHT / 2 - 50.f;
			pos1.y = SCREEN_WIDTH / 16 - 20.f;

			size1.x = 300.f;
			size1.y = 400.f;

			sf::Vector2f size2;
			sf::Vector2f pos2;
			sf::Color color2;

			pos2.x = SCREEN_HEIGHT / 2 - 55.f;
			pos2.y = SCREEN_WIDTH / 11;

			size2.x = 300.f;
			size2.y = 150.f;

			currentTime = gameClock.getElapsedTime().asSeconds();
			deltaTime = currentTime - lastTime;
			lastTime = currentTime;
			waitingTime += deltaTime;

			if (popup == 3)
			{
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && waitingTime >= waitTime)
				{
					if (gameState.mainMenueSelection > 1)
					{
						flag = true;
						just_got_to_screen = true;
						waitingTime = 0;
						gameState.mainMenueSelection -= 1;

						if (gameState.settings_sound_toggle)
						{
							gameState.menueSound.play();
						}
					}
				}

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && waitingTime >= waitTime)
				{
					if (gameState.mainMenueSelection < 2)
					{
						flag = true;
						just_got_to_screen = true;
						waitingTime = 0;
						gameState.mainMenueSelection += 1;

						if (gameState.settings_sound_toggle)
						{
							gameState.menueSound.play();
						}
					}
				}

				if (gameState.mainMenueSelection == 1)
				{
					gameState.pause_screen_naming_yes_text.setOutlineThickness(2.f);
					gameState.pause_screen_naming_no_text.setOutlineThickness(0.f);
				}
				else if (gameState.mainMenueSelection == 2)
				{
					gameState.pause_screen_naming_yes_text.setOutlineThickness(0.f);
					gameState.pause_screen_naming_no_text.setOutlineThickness(2.f);
				}

				if (flag)
				{
					window.clear(clear);

					drawGame(gameState, &window);
					window.display();

					menue1.setSize(size2);
					menue1.setPosition(pos2);
					menue1.setFillColor(color2.Black);
					menue1.setOutlineColor(color2.White);
					menue1.setOutlineThickness(5.f);

					window.draw(menue1);
					
					DisplayTextScoreQuestion(gameState, &window);

					window.display();

					flag = false;
				}

				if (gameState.mainMenueSelection == 1 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && waitingTime > waitTime)
				{
					window.clear(clear);
					waitingTime = 0.f;
					popup = 2;
					flag = true;
					just_got_to_screen = true;
					
					break;
				}

				if (gameState.mainMenueSelection == 2 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && waitingTime > waitTime)
				{
					window.clear(clear);
					waitingTime = 0.f;
					popup = 1;
					flag = true;
					just_got_to_screen = true;
					//gameState.mainMenueSelection = 1;

					break;
				}
			}
			else if (popup == 2)
			{
				
				if (flag)
				{
					const sf::Color clear = sf::Color::Black;
					window.clear(clear);

					drawGame(gameState, &window);
					window.display();

					menue1.setSize(size2);
					menue1.setPosition(pos2);
					menue1.setFillColor(color2.Black);
					menue1.setOutlineColor(color2.White);
					menue1.setOutlineThickness(5.f);

					window.draw(menue1);

					DisplayTextScoreInput(gameState, &window);

					window.display();

					flag = false;
				}

				if (window.pollEvent(gameState.keyboard_event))
				{
					if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && just_got_to_screen != true)
					{
						AddSingleName(gameState, gameState.pause_screen_naming_input_name_text.getString(), gameState.player.score);

						/*SingleScore player = {gameState.pause_screen_naming_input_name_text.getString(), gameState.player.score};
						gameState.LeaderBoard.push_front(player);*/
						
						popup = 1;
						waitingTime = 0;
						flag = true;
						just_got_to_screen = true;

						break;
					}

					if (gameState.keyboard_event.type == sf::Event::TextEntered)
					{
						if (is_a_letter(gameState.keyboard_event.text.unicode))
						{
							gameState.pause_screen_naming_input_name_text.setString(gameState.pause_screen_naming_input_name_text.getString() + (char)gameState.keyboard_event.text.unicode);
							flag = true;
							just_got_to_screen = false;
						}
					}
				}
				
				/*popup = 1;*/
			}
			else if (popup == 1)
			{

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && waitingTime >= waitTime)
				{
					if (gameState.mainMenueSelection > 1)
					{
						flag = true;
						just_got_to_screen = false;
						waitingTime = 0;
						gameState.mainMenueSelection -= 1;

						if (gameState.settings_sound_toggle)
						{
							gameState.menueSound.play();
						}
					}
				}

				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && waitingTime >= waitTime)
				{
					if (gameState.mainMenueSelection < 2)
					{
						flag = true;
						just_got_to_screen = false;
						waitingTime = 0;
						gameState.mainMenueSelection += 1;

						if (gameState.settings_sound_toggle)
						{
							gameState.menueSound.play();
						}
					}
				}

				if (gameState.mainMenueSelection == 1)
				{
					window.clear(clear);
					gameState.pause_screen_continue_text.setOutlineThickness(2.f);
					gameState.pause_screen_exit_game_text.setOutlineThickness(0.f);
				}
				else if (gameState.mainMenueSelection == 2)
				{
					window.clear(clear);
					gameState.pause_screen_continue_text.setOutlineThickness(0.f);
					gameState.pause_screen_exit_game_text.setOutlineThickness(2.f);
				}

				if (flag)
				{
					gameState.pause_screen_naming_input_name_text.setString("");

					drawGame(gameState, &window);
					window.display();

					menue1.setSize(size1);
					menue1.setPosition(pos1);
					menue1.setFillColor(color1.Black);
					menue1.setOutlineColor(color1.White);
					menue1.setOutlineThickness(5.f);

					window.draw(menue1);
					DisplayTextPause(gameState, &window);

					DisplayLeaderBoardPause(gameState, &window, 5);

					//DisplayLeaderBoard(gameState, &window);

					window.display();

					flag = false;
				}

				if (gameState.mainMenueSelection == 1 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && just_got_to_screen != true)
				{
					resetGame(gameState, &window);
					gameState.music.play();
					waitTime = 1.f;
					popup = 3;
					waitingTime = 0;
					gameState.state = STATE_GAME;
					just_got_to_screen = true;

					break;
				}

				if (gameState.mainMenueSelection == 2 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && just_got_to_screen != true)
				{
					gameState.state = STATE_MENUE;
					waitingTime = 0;
					just_got_to_screen = true;
					gameState.music.stop();

					break;
				}
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
			{
				gameState.gameMode = 1;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
			{
				gameState.gameMode = 2;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
			{
				gameState.gameMode = 3;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num4))
			{
				gameState.gameMode = 4;
			}
			else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num5))
			{
				gameState.gameMode = 5;
			}
			
			break;
		}
		case STATE_LEADERBOARD:
		{
			if (gameState.previousState != gameState.state)
			{
				gameState.previousState = gameState.state;

				const sf::Color clear = sf::Color::Black;
				window.clear(clear);

				DisplayLeaderBoardPause(gameState, &window, 10);
				window.display();
			}


			if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
			{
				gameState.state = STATE_MENUE;
				break;
			}


			break;
		}
		case STATE_SETTINGS:
		{
			if (gameState.previousState != gameState.state)
			{
				gameState.previousState = gameState.state;

				
				
				waitingTime = 0;
				waitTime = 0.1f;
			}

			currentTime = gameClock.getElapsedTime().asSeconds();
			deltaTime = currentTime - lastTime;
			lastTime = currentTime;
			waitingTime += deltaTime;

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && waitingTime >= waitTime)
			{
				if (gameState.mainMenueSelection > 1)
				{
					waitingTime = 0;
					gameState.mainMenueSelection -= 1;
					just_got_to_screen = false;

					if (gameState.settings_sound_toggle)
					{
						gameState.menueSound.play();
					}
				}
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && waitingTime >= waitTime)
			{
				if (gameState.mainMenueSelection < 2)
				{
					waitingTime = 0;
					gameState.mainMenueSelection += 1;
					just_got_to_screen = false;

					if (gameState.settings_sound_toggle)
					{
						gameState.menueSound.play();
					}
				}
			}

			if (gameState.mainMenueSelection == 1)
			{
				gameState.settings_screen_sound.setOutlineThickness(2.f);
				gameState.settings_screen_music.setOutlineThickness(0.f);
			}
			else if (gameState.mainMenueSelection == 2)
			{
				gameState.settings_screen_sound.setOutlineThickness(0.f);
				gameState.settings_screen_music.setOutlineThickness(2.f);
			}

			if (gameState.mainMenueSelection == 1 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && waitingTime >= waitTime && !just_got_to_screen)
			{
				if (gameState.settings_sound_toggle)
				{
					gameState.settings_sound_toggle = false;
				}
				else
				{
					gameState.settings_sound_toggle = true;
				}
				waitingTime = 0;
				break;
			}

			if (gameState.mainMenueSelection == 2 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter) && waitingTime >= waitTime && !just_got_to_screen)
			{
				if (gameState.settings_music_toggle)
				{
					gameState.settings_music_toggle = false;
				}
				else
				{
					gameState.settings_music_toggle = true;
				}
				waitingTime = 0;
				break;
			}

			if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
			{
				gameState.state = STATE_MENUE;
				just_got_to_screen = true;
				break;
			}

			const sf::Color clear = sf::Color::Black;
			window.clear(clear);
			DisplayTextSettings(gameState, &window);
			display_checkmark(gameState, &window, gameState.settings_sound_toggle, gameState.settings_music_toggle);
			window.display();
			
			break;
		}

		default:
			gameState.state = STATE_MENUE;
			break;

		}
	}

	// Deinitialization
	return 0;
}


