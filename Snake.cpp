#include "Config.h"
#include "Game.h"
#include "LinkedList.h"
#include "Food.h"
#include "HighScore.h"

#include <raylib.h>

#include <queue>

void drawMenu(const char* title, const char* option[], int optionCount, int selectedOption, int offset);
void drawMainMenu(int selectedOption);
void navigateMenu(int& selectedOption, int optionCount);
void handleMainMenuInput(int& selectedOption, GameState& state);
void drawOverlay();
void drawPauseMenu(int selectedOption);
void handlePauseInput(int& selectedOption, GameState& state);
void handlePauseMenuInput(int& selectedOption, GameState& state);
void drawSnake(const LinkedList& snake);
void drawFood(const Food& food);
void drawHUD(const int& score, const int& highScore, GameState state);
void drawEndScreen(const char* text);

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



void drawMenu(const char* title, const char* option[], int optionCount, int selectedOption, int offset)
{
	// Text Display:
	int constexpr TITLE_FONT_SIZE = 70; 
	int constexpr OPTIONS_FONT_SIZE = 35;
	int constexpr TEXT_SPACING = 10; // For white spaces

	int textBlockHeight = TITLE_FONT_SIZE + (optionCount * OPTIONS_FONT_SIZE) + (optionCount * TEXT_SPACING);

	// Display menu title
	int titleWidth = MeasureText(title, TITLE_FONT_SIZE);

	int titlePosX, titlePosY;
	titlePosX = (SCREEN_WIDTH - titleWidth) / 2;
	titlePosY = ((SCREEN_HEIGHT - textBlockHeight) / 2);

	DrawText(title, titlePosX, titlePosY, TITLE_FONT_SIZE, GREEN);

	// Display options
	int maxOptionWidth = 0;

	const int firstOptionPosY = titlePosY + TITLE_FONT_SIZE + TEXT_SPACING;
	int optionPosY = firstOptionPosY;
	
	for (int i = 0; i < optionCount; i++)
	{
		int optionWidth = MeasureText(option[i], OPTIONS_FONT_SIZE);
		int optionPosX = (SCREEN_WIDTH - optionWidth) / 2;

		DrawText(option[i], optionPosX, optionPosY, OPTIONS_FONT_SIZE, WHITE);

		optionPosY = optionPosY + OPTIONS_FONT_SIZE + TEXT_SPACING;

		if (optionWidth > maxOptionWidth)
		{
			maxOptionWidth = optionWidth;
		}
	}

	constexpr float BORDER_THICKNESS = 4.0f;

	int borderWidth = maxOptionWidth + (2 * offset);
	int borderHeight = OPTIONS_FONT_SIZE + TEXT_SPACING;

	int borderPosX = (SCREEN_WIDTH - borderWidth) / 2;
	int borderPosY = firstOptionPosY + (selectedOption * (OPTIONS_FONT_SIZE + TEXT_SPACING)) - (TEXT_SPACING / 2);

	Rectangle border = {
		float(borderPosX),
		float(borderPosY),
		float(borderWidth),
		float(borderHeight)
	};

	DrawRectangleLinesEx(border, BORDER_THICKNESS, GREEN);
}

void drawMainMenu(int selectedOption)
{
	const char* options[] = { "PLAY", "QUIT" };

	drawMenu("SNAKE", options, 2, selectedOption, 50);
}

void navigateMenu(int& selectedOption, int optionCount)
{
	if (IsKeyPressed(KEY_DOWN))
	{
		if (selectedOption == optionCount - 1)
		{
			selectedOption = 0;
		}
		else
		{
			selectedOption++;
		}
	}
	else if (IsKeyPressed(KEY_UP))
	{
		if (selectedOption == 0)
		{
			selectedOption = optionCount - 1;
		}
		else
		{
			selectedOption--;
		}
	}
}

void handleMainMenuInput(int& selectedOption, GameState& state)
{
	navigateMenu(selectedOption, 2);
	
	if (IsKeyPressed(KEY_ENTER))
	{
		if (selectedOption == 0)
		{
			state = GameState::Restarting;
		}
		else if (selectedOption == 1)
		{
			state = GameState::Quit;
		}
	}
}

void drawOverlay()
{
	//Grayed out background:
	Color customColor = { 80, 80, 80 };
	Color overlayColor = Fade(customColor, 0.5f);
	DrawRectangle(0, HUD_HEIGHT, PLAY_AREA_WIDTH, PLAY_AREA_HEIGHT, overlayColor);
}

void drawPauseMenu(int selectedOption)
{
	drawOverlay();

	const char* options[] = { "RESUME", "RESTART", "MAIN MENU" };

	drawMenu("PAUSED", options, 3, selectedOption, 25);
}

void handlePauseInput(int& selectedOption, GameState& state)
{
	if (state == GameState::Playing && IsKeyPressed(KEY_ESCAPE))
	{
		state = GameState::Paused;
		selectedOption = 0;
	}
	else if (state == GameState::Paused && IsKeyPressed(KEY_ESCAPE))
	{
		state = GameState::Playing;
	}
}

void handlePauseMenuInput(int& selectedOption, GameState& state)
{
	navigateMenu(selectedOption, 3);
	
	if (IsKeyPressed(KEY_ENTER))
	{
		if (selectedOption == 0)
		{
			state = GameState::Playing;
		}
		else if (selectedOption == 1)
		{
			state = GameState::Restarting;
		}
		else if (selectedOption == 2)
		{
			state = GameState::MainMenu;
			selectedOption = 0;
		}
	}
}

void drawSnake(const LinkedList& snake)
{
	Node* current = snake.getHead();

	while (current != nullptr)
	{
		DrawRectangle((*current).getX(), (*current).getY(), CELL_SIZE, CELL_SIZE, GREEN);
		current = (*current).getNextPtr();
	}
}

void drawFood(const Food& food)
{
	DrawRectangle(food.x, food.y, CELL_SIZE, CELL_SIZE, RED);
}

void drawHUD(const int& score, const int& highScore, GameState state)
{
	constexpr int boarderThick = 5;
	DrawRectangle(0, HUD_HEIGHT - boarderThick, SCREEN_WIDTH, boarderThick, GRAY);

	DrawText(TextFormat("High Score: %d", highScore), 7, 7, 25, WHITE);

	int textWidth = MeasureText("Score: 000", 25);
	int posX = (SCREEN_WIDTH - textWidth) / 2;
	DrawText(TextFormat("Score: %d", score), posX, 7, 25, WHITE);

	if (state == GameState::Playing)
	{
		textWidth = MeasureText("ESC to Pause", 22);
		DrawText("ESC to Pause", (SCREEN_WIDTH - textWidth) - 7, 7, 22, WHITE);
	}
	else if(state == GameState::Paused)
	{
		textWidth = MeasureText("ESC to Resume", 22);
		DrawText("ESC to Resume", (SCREEN_WIDTH - textWidth) - 7, 7, 22, WHITE);
	}
}

void drawEndScreen(const char* text)
{
	drawOverlay();

	// Text Display:
	int constexpr TITLE_FONT_SIZE = 50; // For text1: "GAME OVER"
	int constexpr RESTART_FONT_SIZE = 30; // For text2: "PRESS R TO RESTART"
	int constexpr TEXT_SPACING = 10; // For white spaces between text1 and text2

	int textBlockHeight = TITLE_FONT_SIZE + RESTART_FONT_SIZE + TEXT_SPACING;

	int textWidth1 = MeasureText(text, TITLE_FONT_SIZE);
	int textWidth2 = MeasureText("PRESS R TO RESTART", RESTART_FONT_SIZE);

	// For text1
	int textPosX1, textPosY1;
	textPosX1 = (PLAY_AREA_WIDTH - textWidth1) / 2;
	textPosY1 = ((PLAY_AREA_HEIGHT - textBlockHeight + HUD_HEIGHT) / 2);

	DrawText(text, textPosX1, textPosY1, TITLE_FONT_SIZE, WHITE);

	// For text2
	int textPosX2, textPosY2;
	textPosX2 = (PLAY_AREA_WIDTH - textWidth2) / 2;
	textPosY2 = textPosY1 + TITLE_FONT_SIZE + TEXT_SPACING;

	DrawText("PRESS R TO RESTART", textPosX2, textPosY2, RESTART_FONT_SIZE, WHITE);
}
