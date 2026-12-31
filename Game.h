#pragma once

#include "LinkedList.h"
#include "Food.h"

#include <queue>
#include <vector>

enum class MovementStyle
{
	Classic,
	Smooth
};

enum class GameState
{
	Playing,
	Paused,
	Lost,
	Won,
	MainMenu,
	Quit,
	Restarting,
	Settings
};

struct Direction
{
	// Sets the direction for continuous snake movement
	// (X,Y) = (1,0): Move right, (-1,0): Move left, (0,1): Move down, (0,-1): Move up
	int x = 1;
	int y = 0;
};

struct Position
{
	int x;
	int y;
};

struct GameData
{
	LinkedList snake;
	Food food;
	Direction direction;
	std::queue<Direction> inputQueue;
	float accumulatedTime = 0.0f; // Counts how much time has elapsed after the last snake movement
	int score = 0;
	int highScore = 0;
	GameState state = GameState::MainMenu;
	int selectedOption = 0;
	std::vector<Position> previousPositions;
	Food previousFood;
	MovementStyle movementStyle = MovementStyle::Smooth; // Default movement style
};


void initializeSnake(LinkedList& snake);
void handleInput(const Direction& direction, std::queue<Direction>& inputQueue);
bool selfCollision(const LinkedList& snake, int nextX, int nextY);
bool wallCollision(int nextX, int nextY);
void moveSnake(GameData& game);
void generateFood(const LinkedList& snake, Food& food);
void restartGame(GameData& game);
void savePreviousPositions(GameData& game);
