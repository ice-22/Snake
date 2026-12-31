#pragma once

#include "Game.h"

void drawMenu(const char* title, const char* options[], int optionCount, int selectedOption, int offset);
void drawMainMenu(int selectedOption);
void drawPauseMenu(int selectedOption);
void drawOverlay();
void drawSnake(const GameData& game);
void drawFood(const Food& food);
void drawHUD(int score, int highScore, GameState state);
void drawEndScreen(const char* text);
void drawSettingsMenu(int selectedOption, MovementStyle movementStyle);
