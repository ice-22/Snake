#include "LinkedList.h"

#include <raylib.h>

#include <iostream>

int main()
{
	constexpr int SCREEN_WIDTH = 800;
	constexpr int SCREEN_HEIGHT = 600;

	constexpr int CELL_MIDDLE_POSITION_X = 800 / 2;
	constexpr int CELL_MIDDLE_POSITION_Y = 600 / 2;
	constexpr int CELL_SIZE = 40;

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
	SetTargetFPS(60);

	int currentPosX = CELL_MIDDLE_POSITION_X;
	int currentPosY = CELL_MIDDLE_POSITION_Y;
	
	constexpr float MOVE_INTERVAL = 0.2; // Time intereval after which the Snake moves in a set direction
	float accumulatedTime = 0.0; // Counts how much time has elasped after the last snake movement

	// Sets the direction for continous snake movement
	// (X,Y) = (1,0): Move right, (-1,0): Move left, (0,1): Move down, (0,-1): Move up
	int directionX = 1;
	int directionY = 0;
	while (!WindowShouldClose())
	{	
		// Handle key inputs and update current position
		if (IsKeyPressed(KEY_UP))
		{
			currentPosY -= CELL_SIZE;
			
			directionX = 0;
			directionY = -1;
		}
		else if (IsKeyPressed(KEY_DOWN))
		{
			currentPosY += CELL_SIZE;

			directionX = 0;
			directionY = 1;
		}
		else if (IsKeyPressed(KEY_RIGHT))
		{
			currentPosX += CELL_SIZE;

			directionX = 1;
			directionY = 0;
		}
		else if (IsKeyPressed(KEY_LEFT))
		{
			currentPosX -= CELL_SIZE;

			directionX = -1;
			directionY = 0;
		}

		accumulatedTime += GetFrameTime();
		if (accumulatedTime >= 0.2)
		{
			currentPosX = currentPosX + (directionX * CELL_SIZE);
			currentPosY = currentPosY + (directionY * CELL_SIZE);

			accumulatedTime -= MOVE_INTERVAL ;
		}

		// Render at the updated positions
		BeginDrawing();
		ClearBackground(BLACK);
		DrawRectangle(currentPosX, currentPosY, CELL_SIZE, CELL_SIZE, GREEN);
		EndDrawing();
	}

	CloseWindow();

	return 0;
}