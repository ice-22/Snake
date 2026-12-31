#pragma once

#include "Game.h"

void drawMenu(const char* title, const char* option[], int optionCount, int selectedOption, int offset);
void drawMainMenu(int selectedOption);
void drawPauseMenu(int selectedOption);
void drawOverlay();
void drawSnake(const LinkedList& snake);
void drawFood(const Food& food);
void drawHUD(const int& score, const int& highScore, GameState state);
void drawEndScreen(const char* text);
