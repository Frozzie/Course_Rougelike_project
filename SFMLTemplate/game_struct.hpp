/** @file: game_struct.hpp */

#pragma once

//#ifndef GAME_STRUCT_H
//#define GAME_STRUCT_H

#include <SFML/Window/Event.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cassert>
#include <SFML/Audio/Sound.hpp>
#include <list>

//const int SCREEN_WIDTH = 800;
//const int SCREEN_HEIGHT = 600;
//const float INITIAL_SPEED = 100.f; // Pixels per frame 
//const float PLAYER_SIZE = 30.f;
//const float ACCELERATION = 20.f;
//const float APPLE_SIZE = 20.f;
//const float ROCK_SIZE = 40.f;
//
//const int MAX_NUM_APPLES = 100;
//const int NUM_ROCKS = 4;

#define MAX_NUM_APPLES		5
#define MAX_NUM_ROCKS		3
#define APPLE_SIZE			50.f
#define ROCK_SIZE			50.f
#define ACCELERATION		20.f
#define PLAYER_SIZE			50.f
#define INITIAL_SPEED		50.f
#define SCREEN_WIDTH		800
#define SCREEN_HEIGHT		600
#define MAX_SCORE			50
#define GAME_VOLUME			25.f
#define PLAY_AREA_WIDTH		10
#define PLAY_AREA_HEIGHT	8
#define LEADERBOARD_SIZE	10

const std::string resources_path = "Resources/";

typedef enum game_states
{
	STATE_GAME,
	STATE_RESET,
	STATE_MENUE,
	STATE_LEADERBOARD,
	STATE_SETTINGS
};

struct Vector2D
{
	float x;	// = 0;
	float y;	// = 0;
};

enum class PlayerDirection
{
	Right = 0,
	Up,
	Left,
	Down
};

typedef Vector2D Position2D;

typedef void *(DrawMenu)(void);
typedef void* (Keyboard)(void);

struct Player_body
{
	Position2D position = { -100.f, 0.f };
	PlayerDirection direction = PlayerDirection::Right;
	PlayerDirection last_direction = PlayerDirection::Right;
	sf::Sprite* sprite;
	bool draw = false;
};

struct Player 
{
	float speed = INITIAL_SPEED;
	
	sf::Sprite Spr_head;
	sf::Sprite Spr_body_straight;
	sf::Sprite Spr_body_L;
	sf::Sprite Spr_body_R;
	sf::Sprite Spr_tail;

	sf::Texture Texture_head;
	sf::Texture Texture_body_straight;
	sf::Texture Texture_body_L;
	sf::Texture Texture_body_R;
	sf::Texture Texture_tail;

	sf::Sound sound;
	sf::SoundBuffer soundBuffer;

	struct Player_body body[PLAY_AREA_HEIGHT * PLAY_AREA_WIDTH - 2];

	int score = 0;
	int size = 1;
};

struct Apple
{
	Position2D position = { 0, 0 };
	bool isAppleEaten = { false };
	sf::Sprite sprite;
	sf::Texture texture;
	sf::Sound sound;
	sf::SoundBuffer soundBuffer;
};

struct Rock
{
	Position2D position = { 0, 0 };
	sf::Sprite sprite;
	sf::Texture texture;
};

typedef struct 
{
	int score;
	sf::Text text;
	std::string name;
} scoreBoard;

typedef struct
{
	std::string	name;
	int			score;
} SingleScore;

struct GameState
{
	game_states state;
	game_states previousState;

	// Player data
	struct Player player;
	
	//How many tail segments are there, excluding the head

	// Apples data
	struct Apple apples[MAX_NUM_APPLES];
	int apple_num = MAX_NUM_APPLES;

	// Rock data
	struct Rock rocks[MAX_NUM_ROCKS];
	int rock_num = MAX_NUM_ROCKS;
	
	// Global game data

	int gameMode = 1; // 1 - 5 Game speed

	bool gameMenue = true; // true - game screen, settings, play buttons, exc; false - game playing
	
	bool isGamePaused = true;
	
	// Pause time
	bool pauseTime = false;

	// Reset game
	bool reset = false;

	// End game
	bool isGameFinished = false;

	// Settings
	
	bool settings_sound_toggle = true;
	bool settings_music_toggle = true;

	// Score positions

	int score_place[10] =
	{
		SCREEN_HEIGHT / 7 - 60,
		SCREEN_HEIGHT / 7 - 30,
		SCREEN_HEIGHT / 7,
		SCREEN_HEIGHT / 7 + 30,
		SCREEN_HEIGHT / 7 + 60,
		SCREEN_HEIGHT / 7 + 90,
		SCREEN_HEIGHT / 7 + 120,
		SCREEN_HEIGHT / 7 + 150,
		SCREEN_HEIGHT / 7 + 180,
		SCREEN_HEIGHT / 7 + 210
	};
	
	std::list<SingleScore> LeaderBoard;

	// Selected menue
	
	int mainMenueSelection = 1; // 1 - first string, 2 - second string

	// Resources
	sf::Event keyboard_event;

	sf::SoundBuffer eatSoundBuffer;
	sf::SoundBuffer deathSoundBuffer;
	sf::SoundBuffer moveSoundBuffer;
	sf::SoundBuffer menueSoundBuffer;
	sf::SoundBuffer musicBuffer;

	sf::Sound eatSound;
	sf::Sound deathSound;
	sf::Sound moveSound;
	sf::Sound menueSound;
	sf::Sound music;

	sf::Text player_score_text;
	sf::Text help_text_1;

	sf::Text current_mode_text;

	sf::Text game_title;
	sf::Text title_screen_play_text; // play button
	sf::Text title_screen_settings_text; // settings button
	sf::Text title_screen_leaderboard_text; // leaderboard
	sf::Text title_screen_quit_text; // quit game
	sf::Text title_help_text;

	sf::Text pause_screen_continue_text;
	sf::Text pause_screen_exit_game_text; 

	sf::Text pause_screen_naming_question_text;
	sf::Text pause_screen_naming_yes_text;
	sf::Text pause_screen_naming_no_text;
	sf::Text pause_screen_naming_input_name_text;
	sf::Text pause_screen_naming_provide_name_text;

	sf::Text settings_screen_name;
	sf::Text settings_screen_sound;
	sf::Text settings_screen_music;

	// Settings checkmark

	sf::Sprite checkmark_sprite;
	sf::Texture checkmark_texture;

	sf::Font global_font;

	// window

	scoreBoard scores[10];
	scoreBoard *score_table[10];
};


