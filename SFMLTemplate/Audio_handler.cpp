
#include "game_struct.hpp"
#include "Audio_handler.hpp"

void SoundInit(GameState &gameState)
{
	gameState.deathSoundBuffer.loadFromFile(resources_path + "Death.wav");
	gameState.deathSound.setBuffer(gameState.deathSoundBuffer);
	gameState.deathSound.setVolume(GAME_VOLUME);

	gameState.eatSoundBuffer.loadFromFile(resources_path + "AppleEat.wav");
	gameState.eatSound.setBuffer(gameState.eatSoundBuffer);
	gameState.eatSound.setVolume(GAME_VOLUME);

	gameState.moveSoundBuffer.loadFromFile(resources_path + "SnakeMove.wav");
	gameState.moveSound.setBuffer(gameState.moveSoundBuffer);
	gameState.moveSound.setVolume(GAME_VOLUME + 5.f);

	gameState.menueSoundBuffer.loadFromFile(resources_path + "MenueMove.wav");
	gameState.menueSound.setBuffer(gameState.menueSoundBuffer);
	gameState.menueSound.setVolume(GAME_VOLUME + 5.f);

	gameState.musicBuffer.loadFromFile(resources_path + "BackgroundMusic.wav");
	gameState.music.setBuffer(gameState.musicBuffer);
	gameState.music.setVolume(GAME_VOLUME + 10.f);
}