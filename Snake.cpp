#include "Config.h"
#include "Game.h"
#include "Renderer.h"
#include "Menu.h"
#include "LinkedList.h"
#include "Food.h"
#include "HighScore.h"

#include <raylib.h>

#include <queue>

int main()
{
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);

	GameData game;
	game.highScore = loadHighScore();

	// Initial snake
	initializeSnake(game.snake);

	generateFood(game.snake, game.food);

	// Game Loop
	while (!WindowShouldClose() && game.state != GameState::Quit)
	{
		if (game.state == GameState::MainMenu)
		{
			handleMainMenuInput(game.selectedOption, game.state); // Handle the inputs in Main Menu
		}
		else if (game.state == GameState::Paused)
		{
			handlePauseMenuInput(game.selectedOption, game.state); // Handle the inputs in Main Menu
		}
		else if (game.state == GameState::Playing)
		{
			// Handle key inputs and updates the direction
			handleInput(game.direction, game.inputQueue);

			// Moves the snakes coordinates
			moveSnake(game);
		}

		handlePauseInput(game.selectedOption, game.state); // Handles State transition btween Playing and Paused

		if (((game.state == GameState::Won || game.state == GameState::Lost) && IsKeyPressed(KEY_R))
			|| game.state == GameState::Restarting)
		{
			restartGame(game);
		}
		// Render at the updated positions
		BeginDrawing();
		ClearBackground(BLACK);

		if (game.state == GameState::MainMenu)
		{
			drawMainMenu(game.selectedOption);
		}
		else
		{
			drawSnake(game.snake);
			drawHUD(game.score, game.highScore, game.state);

			if (game.state != GameState::Won)
			{
				drawFood(game.food);
			}

			if (game.state == GameState::Won)
			{
				drawEndScreen("YOU WIN!");
			}
			else if (game.state == GameState::Lost)
			{
				drawEndScreen("GAME OVER");
			}
			else if (game.state == GameState::Paused)
			{
				drawPauseMenu(game.selectedOption);
			}
		}
		EndDrawing();
	}

	CloseWindow();

	return 0;
}
