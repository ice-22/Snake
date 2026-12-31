#include "LinkedList.h"
#include "Food.h"

#include <raylib.h>

#include <queue>
#include <fstream>

constexpr int PLAY_AREA_WIDTH = 800;
constexpr int PLAY_AREA_HEIGHT = 600;
constexpr int HUD_HEIGHT = 40;
constexpr int SCREEN_WIDTH = PLAY_AREA_WIDTH;
constexpr int SCREEN_HEIGHT = PLAY_AREA_HEIGHT + HUD_HEIGHT;

constexpr int CELL_SIZE = 40;

constexpr int COLUMNS = PLAY_AREA_WIDTH / CELL_SIZE;
constexpr int ROWS = PLAY_AREA_HEIGHT / CELL_SIZE;

//Coordinates for top left corner
constexpr int START_X = (COLUMNS / 2) * CELL_SIZE;
constexpr int START_Y = ((ROWS / 2) * CELL_SIZE) + HUD_HEIGHT;

constexpr float MOVE_INTERVAL = 0.2f; // Time intereval after which the Snake moves in a set direction

constexpr std::size_t INITIAL_LENGTH = 3; // Initial length of the snake

constexpr std::size_t MAX_INPUT_QUEUE_SIZE = 2;

enum class GameState
{
	Playing,
	Paused,
	Lost,
	Won,
	MainMenu,
	Quit,
	Restarting
};

struct Direction
{
	// Sets the direction for continous snake movement
	// (X,Y) = (1,0): Move right, (-1,0): Move left, (0,1): Move down, (0,-1): Move up
	int x = 1;
	int y = 0;
};

struct GameData
{
	LinkedList snake;
	Food food;
	Direction direction;
	std::queue<Direction> inputQueue;
	float accumulatedTime = 0.0f; // Counts how much time has elasped after the last snake movement
	int score = 0;
	int highScore = 0;
	GameState state = GameState::MainMenu;
	int selectedOption = 0;
};

void drawMainMenu(int selectedOption);
void handleMainMenuInput(int& selectedOption, GameState& state);
void drawPauseMenu(int selectedOption);
void handlePauseInput(int& selectedOption, GameState& state);
void handlePauseMenuInput(int& selectedOption, GameState& state);
void initializeSnake(LinkedList& snake);
void handleInput(const Direction& direction, std::queue<Direction>& inputQueue);
bool selfCollision(const LinkedList& snake, int nextX, int nextY);
bool wallCollision(int nextX, int nextY);
void moveSnake(GameData& game);
void drawSnake(const LinkedList& snake);
void generateFood(LinkedList& snake, Food& food);
void drawFood(const Food& food);
void drawHUD(const int& score, const int& highScore, GameState state);
void restartGame(GameData& game);
void drawEndScreen(const char* text);
int loadHighScore();
void saveHighScore(int highScore);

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


void drawMainMenu(int selectedOption)
{
	// Text Display:
	int constexpr TITLE_FONT_SIZE = 70; // For text1: "SNAKE"
	int constexpr OPTIONS_FONT_SIZE = 35; // For text2: "PLAY", and text3: "QUIT"
	int constexpr TEXT_SPACING = 10; // For white spaces between text1 and text2

	int textBlockHeight = TITLE_FONT_SIZE + (2 * OPTIONS_FONT_SIZE) + (2 * TEXT_SPACING);

	int textWidth1 = MeasureText("SNAKE", TITLE_FONT_SIZE);
	int textWidth2 = MeasureText("PLAY", OPTIONS_FONT_SIZE);
	int textWidth3 = MeasureText("QUIT", OPTIONS_FONT_SIZE);

	// For text1
	int textPosX1, textPosY1;
	textPosX1 = (SCREEN_WIDTH - textWidth1) / 2;
	textPosY1 = ((SCREEN_HEIGHT - textBlockHeight) / 2);

	DrawText("SNAKE", textPosX1, textPosY1, TITLE_FONT_SIZE, GREEN);

	// For text2
	int textPosX2, textPosY2;
	textPosX2 = (SCREEN_WIDTH - textWidth2) / 2;
	textPosY2 = textPosY1 + TITLE_FONT_SIZE + TEXT_SPACING;

	DrawText("PLAY", textPosX2, textPosY2, OPTIONS_FONT_SIZE, WHITE);

	// For text3
	int textPosX3, textPosY3;
	textPosX3 = (SCREEN_WIDTH - textWidth3) / 2;
	textPosY3 = textPosY2 + OPTIONS_FONT_SIZE + TEXT_SPACING;

	DrawText("QUIT", textPosX3, textPosY3, OPTIONS_FONT_SIZE, WHITE);

	// Draw border for selected option
	constexpr int OFFSET = 50;
	constexpr float BORDER_THICKNESS = 4.0f;

	int borderWidth = textWidth2 + (2 * OFFSET);
	int borderHeight = textPosY3 - textPosY2;

	int borderPosX = (SCREEN_WIDTH - borderWidth) / 2;
	int borderPosY1 = textPosY2 - (TEXT_SPACING / 2);
	int borderPosY2 = textPosY3 - (TEXT_SPACING / 2);

	// Initialize the border around PLAY
	Rectangle border = {
		float(borderPosX),
		float(borderPosY1),
		float(borderWidth),
		float(borderHeight)
	};

	// Move the border to QUIT if selected
	if (selectedOption == 1)
	{
		border.y = float(borderPosY2);
	}

	DrawRectangleLinesEx(border, BORDER_THICKNESS, GREEN);
}

void handleMainMenuInput(int& selectedOption, GameState& state)
{
	if (selectedOption == 0 && (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)))
	{
		selectedOption = 1;
	}
	else if (selectedOption == 1 && (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_DOWN)))
	{
		selectedOption = 0;
	}
	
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

void drawPauseMenu(int selectedOption)
{
	//Grayed out background:
	Color customColor = { 80, 80, 80 };
	Color overlayColor = Fade(customColor, 0.5f);
	DrawRectangle(0, HUD_HEIGHT, PLAY_AREA_WIDTH, PLAY_AREA_HEIGHT, overlayColor);

	// Text Display:
	int constexpr TITLE_FONT_SIZE = 70; // For text1: "PAUSED"
	int constexpr OPTIONS_FONT_SIZE = 35; // For text2: "PLAY", and text3: "RESTART", text4 "MAIN MENU"
	int constexpr TEXT_SPACING = 10; // For white spaces between text1 and text2

	int textBlockHeight = TITLE_FONT_SIZE + (3 * OPTIONS_FONT_SIZE) + (3 * TEXT_SPACING);

	int textWidth1 = MeasureText("PAUSED", TITLE_FONT_SIZE);
	int textWidth2 = MeasureText("RESUME", OPTIONS_FONT_SIZE);
	int textWidth3 = MeasureText("RESTART", OPTIONS_FONT_SIZE);
	int textWidth4 = MeasureText("MAIN MENU", OPTIONS_FONT_SIZE);

	// For text1
	int textPosX1, textPosY1;
	textPosX1 = (SCREEN_WIDTH - textWidth1) / 2;
	textPosY1 = ((SCREEN_HEIGHT - textBlockHeight) / 2);

	DrawText("PAUSED", textPosX1, textPosY1, TITLE_FONT_SIZE, GREEN);

	// For text2
	int textPosX2, textPosY2;
	textPosX2 = (SCREEN_WIDTH - textWidth2) / 2;
	textPosY2 = textPosY1 + TITLE_FONT_SIZE + TEXT_SPACING;

	DrawText("RESUME", textPosX2, textPosY2, OPTIONS_FONT_SIZE, WHITE);

	// For text3
	int textPosX3, textPosY3;
	textPosX3 = (SCREEN_WIDTH - textWidth3) / 2;
	textPosY3 = textPosY2 + OPTIONS_FONT_SIZE + TEXT_SPACING;

	DrawText("RESTART", textPosX3, textPosY3, OPTIONS_FONT_SIZE, WHITE);

	// For text4
	int textPosX4, textPosY4;
	textPosX4 = (SCREEN_WIDTH - textWidth4) / 2;
	textPosY4 = textPosY3 + OPTIONS_FONT_SIZE + TEXT_SPACING;

	DrawText("MAIN MENU", textPosX4, textPosY4, OPTIONS_FONT_SIZE, WHITE);

	// Draw border for selected option
	constexpr int OFFSET = 25;
	constexpr float BORDER_THICKNESS = 4.0f;

	int borderWidth = textWidth4 + (2 * OFFSET);
	int borderHeight = textPosY3 - textPosY2;

	int borderPosX = (SCREEN_WIDTH - borderWidth) / 2;
	int borderPosY1 = textPosY2 - (TEXT_SPACING / 2);
	int borderPosY2 = textPosY3 - (TEXT_SPACING / 2);
	int borderPosY3 = textPosY4 - (TEXT_SPACING / 2);

	// Initialize the border around RESUME
	Rectangle border = {
		float(borderPosX),
		float(borderPosY1),
		float(borderWidth),
		float(borderHeight)
	};

	// Move the border to the selected option
	if (selectedOption == 1)
	{
		border.y = float(borderPosY2);
	}
	else if (selectedOption == 2)
	{
		border.y = float(borderPosY3);
	}

	DrawRectangleLinesEx(border, BORDER_THICKNESS, GREEN);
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
	if (selectedOption == 0 && IsKeyPressed(KEY_DOWN))
	{
		selectedOption = 1;
	}
	else if (selectedOption == 0 && IsKeyPressed(KEY_UP))
	{
		selectedOption = 2;
	}
	else if (selectedOption == 1 && IsKeyPressed(KEY_UP))
	{
		selectedOption = 0;
	}
	else if (selectedOption == 1 && IsKeyPressed(KEY_DOWN))
	{
		selectedOption = 2;
	}
	else if (selectedOption == 2 && IsKeyPressed(KEY_UP))
	{
		selectedOption = 1;
	}
	else if (selectedOption == 2 && IsKeyPressed(KEY_DOWN))
	{
		selectedOption = 0;
	}
	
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

void initializeSnake(LinkedList& snake)
{
	for (std::size_t i = INITIAL_LENGTH; i > 0; i--)
	{
		snake.addFront(START_X - (CELL_SIZE * (i - 1)), START_Y);
	}
}

void handleInput(const Direction& direction, std::queue<Direction>& inputQueue)
{
	if (inputQueue.size() >= MAX_INPUT_QUEUE_SIZE)
	{
		return;
	}

	Direction lastDirection = direction;

	if (inputQueue.empty() == false)
	{
		lastDirection = inputQueue.back();
	}

	if (IsKeyPressed(KEY_UP) && lastDirection.x != 0) // UP: (X,Y) = (0,-1) 
	{
		inputQueue.push({ 0, -1});
	}
	else if (IsKeyPressed(KEY_DOWN) && lastDirection.x != 0) // DOWN: (X,Y) = (0,1)
	{
		inputQueue.push({ 0, 1 });
	}
	else if (IsKeyPressed(KEY_RIGHT) && lastDirection.y != 0) // RIGHT: (X,Y) = (1, 0)
	{
		inputQueue.push({ 1, 0 });
	}
	else if (IsKeyPressed(KEY_LEFT) && lastDirection.y != 0) // LEFT: (X,Y) = (-1,0)
	{
		inputQueue.push({ -1, 0 });
	}
}

bool selfCollision(const LinkedList& snake, int nextX, int nextY)
{
	Node* current = snake.getHead();

	for (std::size_t i = 0; i < snake.getSize() - 1; i++)
	{
		if (nextX == (*current).getX() && (nextY == (*current).getY()))
		{
			return true;
		}
		current = (*current).getNextPtr();
	}
	return false;
}

bool wallCollision(int nextX, int nextY)
{
	if (nextX < 0 || nextY < HUD_HEIGHT || nextX >= SCREEN_WIDTH || nextY >= SCREEN_HEIGHT)
	{
		return true;
	}

	return false;
}

void moveSnake(GameData& game)
{
	Node* current = game.snake.getHead();
	game.accumulatedTime += GetFrameTime();

	if (game.accumulatedTime >= MOVE_INTERVAL)
	{
		if (game.inputQueue.empty() == false)
		{
			game.direction.x = game.inputQueue.front().x;
			game.direction.y = game.inputQueue.front().y;

			game.inputQueue.pop();
		}

		int nextX, nextY;
		nextX = (*current).getX() + (game.direction.x * CELL_SIZE);
		nextY = (*current).getY() + (game.direction.y * CELL_SIZE);

		bool foodEaten;
		foodEaten = (nextX == game.food.x && nextY == game.food.y);

		if (wallCollision(nextX, nextY) 
			|| selfCollision(game.snake, nextX, nextY))
		{
			game.state = GameState::Lost;
		}
		else
		{
			game.snake.addFront(nextX, nextY);

			if (foodEaten == false)
			{
				game.snake.removeBack();
			}
			else
			{
				game.score++;
				if (game.score > game.highScore)
				{
					game.highScore = game.score;
					saveHighScore(game.highScore);
				}

				if (game.snake.getSize() == (COLUMNS * ROWS))
				{
					game.state = GameState::Won;
				}
				else
				{
					generateFood(game.snake, game.food);
				}

			}

			game.accumulatedTime -= MOVE_INTERVAL;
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

void generateFood(LinkedList& snake, Food& food)
{
	bool isSame = false;
	int column = 0, row = 0;

	do
	{
		Node* current = snake.getHead();
		isSame = false;

		column = GetRandomValue(0, COLUMNS - 1);
		row = GetRandomValue(0, ROWS - 1);

		food.x = column * CELL_SIZE;
		food.y = (row * CELL_SIZE) + HUD_HEIGHT;

		for (std::size_t i = 0; i < snake.getSize(); i++)
		{
			if (food.x == (*current).getX() && food.y == (*current).getY())
			{
				isSame = true;
				break;
			}
			current = (*current).getNextPtr();
		}

	} while (isSame == true);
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

void restartGame(GameData& game)
{
	//Reset snake length and intial position
	while (game.snake.getSize() != 0)
	{
		game.snake.removeBack();
	}
	initializeSnake(game.snake);

	// Reset snake direction
	game.direction.x = 1;
	game.direction.y = 0;

	while (game.inputQueue.empty() == false)
	{
		game.inputQueue.pop();
	}

	// Reste accumulatedTime
	game.accumulatedTime = 0.0f;

	// Gnenerate new coordinates for food
	generateFood(game.snake, game.food);

	// Reset score
	game.score = 0;

	// reset Game State
	game.state = GameState::Playing;
}

void drawEndScreen(const char* text)
{
	//Grayed out background:
	Color customColor = { 80, 80, 80 };
	Color overlayColor = Fade(customColor, 0.5f);
	DrawRectangle(0, HUD_HEIGHT, PLAY_AREA_WIDTH, PLAY_AREA_HEIGHT, overlayColor);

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

void saveHighScore(int highScore)
{
	std::ofstream outFile("highscore.txt");

	if (outFile.is_open() == true)
	{
		outFile << highScore;
	}
}

int loadHighScore()
{
	std::ifstream inFile("highscore.txt");

	int hisghscore = 0;
	if ((inFile >> hisghscore) && (hisghscore >= 0))
	{
		return hisghscore;
	}
	return 0;
}
