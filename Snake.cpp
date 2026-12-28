#include "LinkedList.h"

#include <raylib.h>

#include <iostream>

void initializeSnake();

int main()
{
	constexpr int SCREEN_WIDTH = 800;
	constexpr int SCREEN_HEIGHT = 600;

	constexpr int CELL_SIZE = 40;

	constexpr int COLUMNS = SCREEN_WIDTH / CELL_SIZE;
	constexpr int ROWS = SCREEN_HEIGHT / CELL_SIZE;

	//Coordinates for top left corner
	constexpr int START_X = (COLUMNS / 2) * CELL_SIZE;
	constexpr int START_Y = (ROWS / 2) * CELL_SIZE;
	

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
	SetTargetFPS(60);
	
	constexpr float MOVE_INTERVAL = 0.2; // Time intereval after which the Snake moves in a set direction
	float accumulatedTime = 0.0; // Counts how much time has elasped after the last snake movement

	// Sets the direction for continous snake movement
	// (X,Y) = (1,0): Move right, (-1,0): Move left, (0,1): Move down, (0,-1): Move up
	int directionX = 1;
	int directionY = 0;

	// Initial Snake
	constexpr std::size_t INITITAL_LENGTH = 3; // Initial length of the snake
	LinkedList snake;
	for (std::size_t i = INITITAL_LENGTH; i > 0; i--)
	{
		snake.addFront(START_X - (CELL_SIZE * (i - 1)), START_Y);
	}

	bool dirChange = false; // Variable to prevent 180 degree turn when pressing two keys at the same time

	while (!WindowShouldClose())
	{	

		// Handle key inputs and update current position
		if (IsKeyPressed(KEY_UP))
		{
			if (directionX != 0 && directionY != 1 && (dirChange == false))
			{
				directionX = 0;
				directionY = -1;

				dirChange = true;
			}
		}
		else if (IsKeyPressed(KEY_DOWN))
		{
			if (directionX != 0 && directionY != -1 && (dirChange == false))
			{
				directionX = 0;
				directionY = 1;

				dirChange = true;
			}
		}
		else if (IsKeyPressed(KEY_RIGHT))
		{
			if (directionX != -1 && directionY != 0 && (dirChange == false))
			{
				directionX = 1;
				directionY = 0;

				dirChange = true;
			}
		}
		else if (IsKeyPressed(KEY_LEFT))
		{
			if (directionX != 1 && directionY != 0 && (dirChange == false))
			{
				directionX = -1;
				directionY = 0;

				dirChange = true;
			}
		}

		Node* current = snake.getHead();
		accumulatedTime += GetFrameTime();
		if (accumulatedTime >= MOVE_INTERVAL)
		{
			snake.addFront((*current).getX() + (directionX * CELL_SIZE), (*current).getY() + (directionY * CELL_SIZE));
			snake.removeBack();

			accumulatedTime -= MOVE_INTERVAL ;

			dirChange = false;
		}

		// Render at the updated positions
		BeginDrawing();
		ClearBackground(BLACK);

		current = snake.getHead();
		while (current != nullptr)
		{
			DrawRectangle((*current).getX(), (*current).getY(), CELL_SIZE, CELL_SIZE, GREEN);
			current = (*current).getNextPtr();
		}

		EndDrawing();
	}

	CloseWindow();

	return 0;
}