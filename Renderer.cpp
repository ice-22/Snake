#include "Renderer.h"
#include "Config.h"

#include <raylib.h>

#include <algorithm>


void drawMenu(const char* title, const char* options[], int optionCount, int selectedOption, int offset)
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
		int optionWidth = MeasureText(options[i], OPTIONS_FONT_SIZE);
		int optionPosX = (SCREEN_WIDTH - optionWidth) / 2;

		DrawText(options[i], optionPosX, optionPosY, OPTIONS_FONT_SIZE, WHITE);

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
	const char* options[] = { "PLAY", "SETTINGS", "QUIT" };

	drawMenu("SNAKE", options, 3, selectedOption, 50);
}

void drawPauseMenu(int selectedOption)
{
	drawOverlay();

	const char* options[] = { "RESUME", "RESTART", "MAIN MENU" };

	drawMenu("PAUSED", options, 3, selectedOption, 25);
}

void drawOverlay()
{
	//Grayed out background:
	Color customColor = { 80, 80, 80 };
	Color overlayColor = Fade(customColor, 0.5f);
	DrawRectangle(0, HUD_HEIGHT, PLAY_AREA_WIDTH, PLAY_AREA_HEIGHT, overlayColor);
}

void drawSnake(const GameData& game)
{
	float progress = std::clamp(game.accumulatedTime / MOVE_INTERVAL, 0.0f, 1.0f);
	if (game.state == GameState::Won || game.state == GameState::Lost)
	{
		progress = 1.0f;
	}

	Node* current = game.snake.getHead();
	std::size_t i = 0;

	while (current != nullptr)
	{
		float visualX = (*current).getX();
		float visualY = (*current).getY();

		// Linear interpolation
		if (game.movementStyle == MovementStyle::Smooth && i < game.previousPositions.size())
		{

			int previousX = game.previousPositions[i].x;
			int previousY = game.previousPositions[i].y;

			int movementX = (*current).getX() - previousX;
			int movementY = (*current).getY() - previousY;

			visualX = previousX + movementX * progress;
			visualY = previousY + movementY * progress;

			// Detect and fill corners
			if (i > 0)
			{
				const Node* ahead = (*current).getPrevPtr();
				int aheadMovementX = (*ahead).getX() - game.previousPositions[i - 1].x;
				int aheadMovementY = (*ahead).getY() - game.previousPositions[i - 1].y;

				if ((movementX != 0 && aheadMovementY != 0) ||
					(movementY != 0 && aheadMovementX != 0))
				{
					DrawRectangle((*current).getX(), (*current).getY(), CELL_SIZE, CELL_SIZE, GREEN);
				}
			}
		}

		Rectangle segment = {
			visualX, 
			visualY, 
			float(CELL_SIZE), 
			float(CELL_SIZE)
		};
		DrawRectangleRec(segment, GREEN);

		current = (*current).getNextPtr();
		i++;
	}
}

void drawFood(const Food& food)
{
	DrawRectangle(food.x, food.y, CELL_SIZE, CELL_SIZE, RED);
}

void drawHUD(int score, int highScore, GameState state)
{
	constexpr int borderThickness = 5;
	DrawRectangle(0, HUD_HEIGHT - borderThickness, SCREEN_WIDTH, borderThickness, GRAY);

	DrawText(TextFormat("High Score: %d", highScore), 7, 7, 25, WHITE);

	int textWidth = MeasureText("Score: 000", 25);
	int posX = (SCREEN_WIDTH - textWidth) / 2;
	DrawText(TextFormat("Score: %d", score), posX, 7, 25, WHITE);

	if (state == GameState::Playing)
	{
		textWidth = MeasureText("ESC to Pause", 22);
		DrawText("ESC to Pause", (SCREEN_WIDTH - textWidth) - 7, 7, 22, WHITE);
	}
	else if (state == GameState::Paused)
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

void drawSettingsMenu(int selectedOption, MovementStyle movementStyle)
{
	const char* movementText;

	if (movementStyle == MovementStyle::Classic)
	{
		movementText = "MOVEMENT: CLASSIC";
	}
	else
	{
		movementText = "MOVEMENT: SMOOTH";
	}

	const char* options[] = { movementText, "BACK" };

	drawMenu("SETTINGS", options, 2, selectedOption, 25);
}
