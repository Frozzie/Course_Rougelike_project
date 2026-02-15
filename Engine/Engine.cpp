#include "pch.h"
#include "Engine.h"
#include <iostream>

Engine::Engine() {}

void Engine::Initialize()
{
	std::cout << "Engine initialized." << std::endl;
}

void Engine::Run() 
{
	std::cout << "Engine running!" << std::endl;
}