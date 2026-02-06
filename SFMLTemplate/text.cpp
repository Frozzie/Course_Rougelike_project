
#include "game_struct.hpp"
#include "draw_game.hpp"
#include "text.hpp"

void initText(GameState& gameState)
{
	const sf::Color text_color = sf::Color::White;
	const sf::Color outline_color = sf::Color::Blue;
	gameState.global_font.loadFromFile(resources_path + "Fonts/Roboto-Regular.ttf");

	gameState.help_text_1.setFont(gameState.global_font);
	//gameState.help_text_1.setFillColor(text_color);
	gameState.help_text_1.setCharacterSize(20.f);
	gameState.help_text_1.setOutlineColor(outline_color);
	
	gameState.player_score_text = gameState.help_text_1; //!!!!!!
	gameState.scores[0].text = gameState.help_text_1;
	gameState.scores[1].text = gameState.scores[0].text;
	gameState.scores[2].text = gameState.scores[1].text;
	gameState.scores[3].text = gameState.scores[2].text;
	gameState.current_mode_text = gameState.scores[0].text;
	gameState.title_help_text = gameState.current_mode_text;
	gameState.title_screen_play_text = gameState.title_help_text;
	gameState.title_screen_settings_text = gameState.title_screen_play_text;
	gameState.title_screen_leaderboard_text = gameState.title_screen_settings_text;
	gameState.title_screen_quit_text = gameState.title_screen_leaderboard_text;
	gameState.game_title = gameState.current_mode_text;
	gameState.pause_screen_continue_text = gameState.current_mode_text;
	gameState.pause_screen_exit_game_text = gameState.current_mode_text;
	gameState.pause_screen_naming_yes_text = gameState.current_mode_text;
	gameState.pause_screen_naming_no_text = gameState.current_mode_text;
	gameState.pause_screen_naming_input_name_text = gameState.current_mode_text;
	gameState.pause_screen_naming_provide_name_text = gameState.current_mode_text;
	gameState.pause_screen_naming_question_text = gameState.current_mode_text;
	gameState.settings_screen_name = gameState.current_mode_text;
	gameState.settings_screen_sound = gameState.current_mode_text;
	gameState.settings_screen_music = gameState.current_mode_text;

	gameState.help_text_1.setPosition(SCREEN_WIDTH / 20 + 10.f, SCREEN_HEIGHT / 1.25f - 10.f);
	gameState.help_text_1.setString("Press 1, 2, 3, 4. To change diffulties, 1 being the easiest and 4 being hardest.");
	
	const sf::Color txt_outline = sf::Color::Black;

	gameState.player_score_text.setPosition(25.f, 25.f);
	gameState.player_score_text.setString(std::to_string(gameState.player.score));
	gameState.player_score_text.setCharacterSize(25.f);
	gameState.player_score_text.setOutlineThickness(2.f);
	gameState.player_score_text.setOutlineColor(txt_outline);

	gameState.scores[0].text.setPosition(SCREEN_WIDTH / 2 - 50.f , gameState.score_place[0]);
	gameState.scores[1].text.setPosition(SCREEN_WIDTH / 2 - 50.f, gameState.score_place[1]);
	gameState.scores[2].text.setPosition(SCREEN_WIDTH / 2 - 50.f, gameState.score_place[2]);
	gameState.scores[3].text.setPosition(SCREEN_WIDTH / 2 - 50.f, gameState.score_place[3]);

	gameState.scores[0].text.setString("Player: " + std::to_string(gameState.player.score));
	gameState.scores[1].text.setString("Mark: " + std::to_string(gameState.scores[1].score));
	gameState.scores[2].text.setString("Carl: " + std::to_string(gameState.scores[2].score));
	gameState.scores[3].text.setString("Clara: " + std::to_string(gameState.scores[3].score));

	gameState.current_mode_text.setPosition(SCREEN_WIDTH - 250.f, 20.f);
	gameState.current_mode_text.setString("Current difficulty: " + std::to_string(gameState.gameMode));

	gameState.title_help_text.setPosition(10.f, SCREEN_HEIGHT - 30.f);
	gameState.title_help_text.setString("To navigate UI, press up or down arrows. To select a option press enter.");

	gameState.game_title.setPosition(SCREEN_WIDTH / 2.f - 120.f, 50.f);
	gameState.game_title.setString("SNAKE");
	gameState.game_title.setCharacterSize(70.f);

	gameState.title_screen_play_text.setPosition(SCREEN_WIDTH / 2.f - 45.f, SCREEN_HEIGHT / 3.f);
	gameState.title_screen_play_text.setString("Play");
	gameState.title_screen_play_text.setCharacterSize(40.f);

	gameState.title_screen_settings_text.setPosition(SCREEN_WIDTH / 2.f - 80.f, SCREEN_HEIGHT / 3.f + 50.f);
	gameState.title_screen_settings_text.setString("Settings");
	gameState.title_screen_settings_text.setCharacterSize(40.f);

	gameState.title_screen_leaderboard_text.setPosition(SCREEN_WIDTH / 2.f - 120.f, SCREEN_HEIGHT / 3.f + 100.f);
	gameState.title_screen_leaderboard_text.setString("Leaderboard");
	gameState.title_screen_leaderboard_text.setCharacterSize(40.f);

	gameState.title_screen_quit_text.setPosition(SCREEN_WIDTH / 2.f - 50.f, SCREEN_HEIGHT / 3.f + 150.f);
	gameState.title_screen_quit_text.setString("Quit");
	gameState.title_screen_quit_text.setCharacterSize(40.f);

	gameState.pause_screen_continue_text.setPosition(SCREEN_WIDTH / 2 - 75.f, SCREEN_HEIGHT / 2.5f);
	gameState.pause_screen_continue_text.setString("Continue");
	gameState.pause_screen_continue_text.setCharacterSize(30.f);

	gameState.pause_screen_exit_game_text.setPosition(SCREEN_WIDTH / 2 - 125.f, SCREEN_HEIGHT / 2.5f + 40.f);
	gameState.pause_screen_exit_game_text.setString("Exit to main menue");
	gameState.pause_screen_exit_game_text.setCharacterSize(30.f);

	gameState.pause_screen_naming_question_text.setPosition(SCREEN_WIDTH / 2 - 90.f, SCREEN_HEIGHT / 8 + 10.f);
	gameState.pause_screen_naming_question_text.setString("Input name?");
	gameState.pause_screen_naming_question_text.setCharacterSize(30.f);

	gameState.pause_screen_naming_yes_text.setPosition(SCREEN_WIDTH / 2 - 30.f, SCREEN_HEIGHT / 8 + 70.f);
	gameState.pause_screen_naming_yes_text.setString("Yes");
	gameState.pause_screen_naming_yes_text.setCharacterSize(25.f);

	gameState.pause_screen_naming_no_text.setPosition(SCREEN_WIDTH / 2 - 25.f, SCREEN_HEIGHT / 8 + 100.f);
	gameState.pause_screen_naming_no_text.setString("No");
	gameState.pause_screen_naming_no_text.setCharacterSize(25.f);

	gameState.pause_screen_naming_input_name_text.setPosition(SCREEN_WIDTH / 2 - 50.f, SCREEN_HEIGHT / 8 + 50.f);
	gameState.pause_screen_naming_input_name_text.setString(""); // blank
	gameState.pause_screen_naming_input_name_text.setCharacterSize(25.f);

	gameState.pause_screen_naming_provide_name_text.setPosition(SCREEN_WIDTH / 2 - 140.f, SCREEN_HEIGHT / 8 + 10.f);
	gameState.pause_screen_naming_provide_name_text.setString("Write your name:");
	gameState.pause_screen_naming_provide_name_text.setCharacterSize(35.f);

	gameState.settings_screen_name.setPosition(SCREEN_WIDTH / 2 - 100.f, SCREEN_HEIGHT / 8 - 40.f);
	gameState.settings_screen_name.setString("Settings");
	gameState.settings_screen_name.setCharacterSize(60.f);

	gameState.settings_screen_sound.setPosition(SCREEN_WIDTH / 2 - 140.f, SCREEN_HEIGHT / 8 + 80.f);
	gameState.settings_screen_sound.setString("Sound");
	gameState.settings_screen_sound.setCharacterSize(40.f);

	gameState.settings_screen_music.setPosition(SCREEN_WIDTH / 2 - 140.f, SCREEN_HEIGHT / 8 + 160.f);
	gameState.settings_screen_music.setString("Music");
	gameState.settings_screen_music.setCharacterSize(40.f);
}

// Figure out how to make this function universal

void TextSelect(GameState& gameState)
{
	if (gameState.mainMenueSelection == 1)
	{
		gameState.title_screen_play_text.setOutlineThickness(2.f);
		gameState.title_screen_settings_text.setOutlineThickness(0.f);
	}
	else if (gameState.mainMenueSelection == 2)
	{
		gameState.title_screen_play_text.setOutlineThickness(0.f);
		gameState.title_screen_settings_text.setOutlineThickness(2.f);
		gameState.title_screen_leaderboard_text.setOutlineThickness(0.f);
	}
	else if (gameState.mainMenueSelection == 3)
	{
		gameState.title_screen_settings_text.setOutlineThickness(0.f);
		gameState.title_screen_leaderboard_text.setOutlineThickness(2.f);
		gameState.title_screen_quit_text.setOutlineThickness(0.f);
	}
	else
	{
		gameState.title_screen_leaderboard_text.setOutlineThickness(0.f);
		gameState.title_screen_quit_text.setOutlineThickness(2.f);
	}
}

void DisplayTextSettings(GameState& gameState, sf::RenderWindow* window)
{
	window->draw(gameState.settings_screen_name);
	window->draw(gameState.settings_screen_sound);
	window->draw(gameState.settings_screen_music);
}

void DisplayTextPause(GameState& gameState, sf::RenderWindow* window)
{
	const sf::Color clear = sf::Color::Black;
	//window->clear(clear);

	window->draw(gameState.help_text_1);
	window->draw(gameState.title_help_text);
	window->draw(gameState.pause_screen_continue_text);
	window->draw(gameState.pause_screen_exit_game_text);
}

void DisplayTextScoreQuestion(GameState& gameState, sf::RenderWindow* window)
{
	const sf::Color clear = sf::Color::Black;
	//window->clear(clear);

	window->draw(gameState.pause_screen_naming_question_text);
	window->draw(gameState.pause_screen_naming_yes_text);
	window->draw(gameState.pause_screen_naming_no_text);
}

void DisplayTextScoreInput(GameState& gameState, sf::RenderWindow* window)
{
	const sf::Color clear = sf::Color::Black;
	//window->clear(clear);

	window->draw(gameState.pause_screen_naming_provide_name_text);
	window->draw(gameState.pause_screen_naming_input_name_text);

}

void DisplayLeaderBoard(GameState& gameState, sf::RenderWindow* window)
{
	for (int i = 0; i < 4; i++)
	{
		scoreBoard* score = gameState.score_table[i];
		score->text.setPosition(SCREEN_WIDTH / 2 - 50, gameState.score_place[i]);
		window->draw(score->text);
	}
}

void DisplayTextMenue(GameState& gameState, sf::RenderWindow* window)
{
	const sf::Color clear = sf::Color::Black;
	window->clear(clear);

	window->draw(gameState.game_title);
	window->draw(gameState.title_help_text);
	window->draw(gameState.title_screen_play_text);
	window->draw(gameState.title_screen_settings_text);
	window->draw(gameState.title_screen_leaderboard_text);
	window->draw(gameState.title_screen_quit_text);
}

void sortScoreTable(scoreBoard** score_table, int table_size)
{
	if (table_size <= 1)
	{
		return;
	}

	int middle = score_table[table_size / 2]->score;
	scoreBoard** left = &score_table[0];
	scoreBoard** right = &score_table[table_size - 1];

	// Find first element from left that is greater than middle and first element from right that is less than middle and swap them
	while (left <= right)
	{
		while ((*left)->score < middle)
		{
			left++;
		}
		while ((*right)->score > middle)
		{
			right--;
		}
		if (left <= right)
		{
			//swap left and right
			scoreBoard* temp = *left;
			*left = *right;
			*right = temp;
			left++;
			right--;
		}
	}

	sortScoreTable(score_table, int(right - score_table + 1));
	sortScoreTable(left, int(table_size - (left - score_table)));
}

//void menueSelect(GameState& gameState, int max) // func to use in a screen to select menue..
//{
//
//	DisplayTextMenue(gameState, &window);
//	TextSelect(gameState);
//
//	/*currentTime = gameClock.getElapsedTime().asSeconds();
//	deltaTime = currentTime - lastTime;
//	lastTime = currentTime;
//
//	waitingTime += deltaTime;*/
//
//	if (gameState.mainMenueSelection == 1 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
//	{
//		gameState.state = STATE_GAME;
//		gameClock.restart();
//		break;
//	}
//
//	if (gameState.mainMenueSelection == 4 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
//	{
//		gameState.state = STATE_LEADERBOARD;
//		break;
//	}
//
//	if (gameState.mainMenueSelection == 5 && sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
//	{
//		window.close();
//		break;
//	}
//
//	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && waitingTime >= waitTime)
//	{
//		if (gameState.mainMenueSelection < 5)
//		{
//			waitingTime = 0;
//			gameState.mainMenueSelection += 1;
//		}
//	}
//
//	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && waitingTime >= waitTime)
//	{
//		if (gameState.mainMenueSelection > 1)
//		{
//			waitingTime = 0;
//			gameState.mainMenueSelection -= 1;
//		}
//	}
//}