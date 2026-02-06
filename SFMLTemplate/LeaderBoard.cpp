
#include "LeaderBoard.hpp"
#include "game_struct.hpp"
#include <list>

void InitLeaderBoard(GameState &gameState)
{
	SingleScore empty = {
		"Empty", 0
	};

	for (int i = 0; i < LEADERBOARD_SIZE; i++)
	{
		gameState.LeaderBoard.push_back(empty);
	}
}

static bool cmpLeaderBoard(const SingleScore& a, const SingleScore& b)
{
	return (a.score > b.score);
}

void DisplayLeaderBoardPause(GameState& gameState, sf::RenderWindow* window, int num)
{
	gameState.LeaderBoard.sort(cmpLeaderBoard);

	
	auto l = gameState.LeaderBoard.begin();

	scoreBoard score;
	score.text.setFont(gameState.global_font);

	for (int i = 0; i < num; i++)
	{
		score.text.setString(l->name + ": " + std::to_string(l->score));
		score.text.setPosition(SCREEN_WIDTH / 2 - 50, gameState.score_place[i]);

		l++;

		window->draw(score.text);
	}
}

void AddSingleName(GameState& gameState, std::string str, int score)
{
	SingleScore pscore;
	pscore.name = str;
	pscore.score = score;

	gameState.LeaderBoard.push_front(pscore);
	gameState.LeaderBoard.sort(cmpLeaderBoard);
	gameState.LeaderBoard.pop_back();
}