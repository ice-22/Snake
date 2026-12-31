#pragma once

#include "Game.h"


void navigateMenu(int& selectedOption, int optionCount);
void handleMainMenuInput(int& selectedOption, GameState& state);
void handlePauseMenuInput(int& selectedOption, GameState& state);
void handlePauseInput(int& selectedOption, GameState& state);
