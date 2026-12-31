#include "Config.h"
#include "Game.h"
#include "Renderer.h"
#include "Menu.h"
#include "HighScore.h"

#include <raylib.h>

int main()
{
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);

	GameData game;
	game.highScore = loadHighScore();

	// Initial snake
	initializeSnake(game.snake);
	savePreviousPositions(game);

	generateFood(game.snake, game.food);
	game.previousFood = game.food;

	// Game Loop
	while (!WindowShouldClose() && game.state != GameState::Quit)
	{
		handlePauseInput(game.selectedOption, game.state); // Handles State transition between Playing and Paused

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

			// Moves the snake's coordinates
			moveSnake(game);
		}
		else if (game.state == GameState::Settings)
		{
			handleSettingsMenuInput(game.selectedOption, game.movementStyle, game.state);
		}

		if (((game.state == GameState::Won || game.state == GameState::Lost) && IsKeyPressed(KEY_R))
			|| game.state == GameState::Restarting)
		{
			restartGame(game);
		}

		if (game.state == GameState::Quit)
		{
			break;
		}

		// Render at the updated positions
		BeginDrawing();
		ClearBackground(BLACK);

		if (game.state == GameState::MainMenu)
		{
			drawMainMenu(game.selectedOption);
		}
		else if (game.state == GameState::Settings)
		{
			drawSettingsMenu(game.selectedOption, game.movementStyle);
		}
		else
		{
			if (game.state != GameState::Won)
			{
				if (game.movementStyle == MovementStyle::Classic ||
					game.state == GameState::Lost ||
					game.accumulatedTime >= MOVE_INTERVAL)
				{
					drawFood(game.food);
				}
				else
				{
					drawFood(game.previousFood);
				}
			}

			drawSnake(game);
			drawHUD(game.score, game.highScore, game.state);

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
