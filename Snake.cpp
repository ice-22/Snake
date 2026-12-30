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
	int x = 1;
	int y = 0;
};

void drawMainMenu(int selectedOption);
void handleMainMenuInput(int& selectedOption, GameState& state);
void drawPauseMenu(int selectedOption);
void handlePauseInput(int& selectedOption, GameState& state);
void handlePauseMenuInput(int& selectedOption, GameState& state);
void initializeSnake(LinkedList& snake);
void handleInput(int directionX, int directionY, std::queue<Direction>& inputQueue);
bool selfCollision(LinkedList& snake, int directionX, int directionY);
bool wallCollision(LinkedList& snake, int directionX, int directionY);
void moveSnake(LinkedList& snake, float& accumulatedTime, int& directionX, int& directionY, std::queue<Direction>& inputQueue, 
	Food& food, int& score, int& highScore, GameState& state);
void drawSnake(const LinkedList& snake);
void generateFood(LinkedList& snake, Food& food);
void drawFood(const Food& food);
void drawHUD(const int& score, const int& highScore, GameState state);
void restartGame(LinkedList& snake, int& directionX, int& directionY, std::queue<Direction>& inputQueue, 
	float& accumulatedTime, Food& food, int& score, GameState& state);
void drawEndScreen(const char* text);
int loadHighScore();
void saveHighScore(int highScore);

int main()
{
	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");
	SetTargetFPS(60);
	SetExitKey(KEY_NULL);
	
	float accumulatedTime = 0.0f; // Counts how much time has elasped after the last snake movement

	// Initial snake
	LinkedList snake;
	initializeSnake(snake);

	Food food;
	generateFood(snake, food);

	// Sets the direction for continous snake movement
	// (X,Y) = (1,0): Move right, (-1,0): Move left, (0,1): Move down, (0,-1): Move up
	int directionX = 1;
	int directionY = 0;

	int score = 0;
	int highScore = loadHighScore();

	GameState state = GameState::MainMenu;

	int selectedOption = 0;

	std::queue<Direction> inputQueue;

	// Game Loop
	while (!WindowShouldClose() && state != GameState::Quit)
	{
		if (state == GameState::MainMenu)
		{
			handleMainMenuInput(selectedOption, state); // Handle the inputs in Main Menu
		}
		else if (state == GameState::Paused)
		{
			handlePauseMenuInput(selectedOption, state); // Handle the inputs in Main Menu
			
			/*if (state == GameState::Restarting)
			{
				restartGame(snake, directionX, directionY, dirChange, accumulatedTime, food, score, state);
			}*/

		}
		else if (state == GameState::Playing)
		{
			// Handle key inputs and updates the direction
			handleInput(directionX, directionY, inputQueue);

			// Moves the snakes coordinates
			moveSnake(snake, accumulatedTime, directionX, directionY, inputQueue, food, score, highScore, state);
		}

		handlePauseInput(selectedOption, state); // Handles State transition btween Playing and Paused

		if (((state == GameState::Won || state == GameState::Lost) && IsKeyPressed(KEY_R)) 
			|| state == GameState::Restarting)
		{
			restartGame(snake, directionX, directionY, inputQueue, accumulatedTime, food, score, state);
		}

		// Render at the updated positions
		BeginDrawing();
		ClearBackground(BLACK);

		if (state == GameState::MainMenu)
		{
			drawMainMenu(selectedOption);
		}
		else
		{
			drawSnake(snake);
			drawHUD(score, highScore, state);

			if (state != GameState::Won)
			{
				drawFood(food);
			}

			if (state == GameState::Won)
			{
				drawEndScreen("YOU WIN!");
			}
			else if (state == GameState::Lost)
			{
				drawEndScreen("GAME OVER");
			}
			else if (state == GameState::Paused)
			{
				drawPauseMenu(selectedOption);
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

void handleInput(int directionX, int directionY, std::queue<Direction>& inputQueue)
{
	if (inputQueue.size() >= MAX_INPUT_QUEUE_SIZE)
	{
		return;
	}

	Direction lastDirection = { directionX, directionY };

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

bool selfCollision(LinkedList& snake, int directionX, int directionY)
{
	Node* current = snake.getHead();
	int nextX, nextY;

	nextX = (*current).getX() + (directionX * CELL_SIZE);
	nextY = (*current).getY() + (directionY * CELL_SIZE);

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

bool wallCollision(LinkedList& snake, int directionX, int directionY)
{
	Node* current = snake.getHead();
	int nextX, nextY;

	nextX = (*current).getX() + (directionX * CELL_SIZE);
	nextY = (*current).getY() + (directionY * CELL_SIZE);

	if (nextX < 0 || nextY < HUD_HEIGHT || nextX >= SCREEN_WIDTH || nextY >= SCREEN_HEIGHT)
	{
		return true;
	}

	return false;
}

void moveSnake(LinkedList& snake, float& accumulatedTime, int& directionX, int& directionY, std::queue<Direction>& inputQueue,
	Food& food, int& score, int& highScore, GameState& state)
{
	Node* current = snake.getHead();
	accumulatedTime += GetFrameTime();

	if (accumulatedTime >= MOVE_INTERVAL)
	{
		if (inputQueue.empty() == false)
		{
			directionX = inputQueue.front().x;
			directionY = inputQueue.front().y;

			inputQueue.pop();
		}

		int nextX, nextY;
		nextX = (*current).getX() + (directionX * CELL_SIZE);
		nextY = (*current).getY() + (directionY * CELL_SIZE);

		bool foodEaten;
		foodEaten = (nextX == food.x && nextY == food.y);

		if (wallCollision(snake, directionX, directionY) || selfCollision(snake, directionX, directionY))
		{
			state = GameState::Lost;
		}
		else
		{
			snake.addFront((*current).getX() + (directionX * CELL_SIZE), (*current).getY() + (directionY * CELL_SIZE));

			if (foodEaten == false)
			{
				snake.removeBack();
			}
			else
			{
				score++;
				if (score > highScore)
				{
					highScore = score;
					saveHighScore(highScore);
				}

				if (snake.getSize() == (COLUMNS * ROWS))
				{
					state = GameState::Won;
				}
				else
				{
					generateFood(snake, food);
				}

			}

			accumulatedTime -= MOVE_INTERVAL;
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

void restartGame(LinkedList& snake, int& directionX, int& directionY, std::queue<Direction>& inputQueue,
	float& accumulatedTime, Food& food, int& score, GameState& state)
{
	//Reset snake length and intial position
	while (snake.getSize() != 0)
	{
		snake.removeBack();
	}
	initializeSnake(snake);

	// Reset snake direction
	directionX = 1;
	directionY = 0;

	for (std::size_t i = 0; i < inputQueue.size(); i++)
	{
		inputQueue.pop();
	}

	// Reste accumulatedTime
	accumulatedTime = 0.0f;

	// Gnenerate new coordinates for food
	generateFood(snake, food);

	// Reset score
	score = 0;

	// reset Game State
	state = GameState::Playing;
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
