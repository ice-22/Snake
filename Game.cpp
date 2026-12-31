#include "Game.h"
#include "Config.h"
#include "HighScore.h"

#include <raylib.h>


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
		inputQueue.push({ 0, -1 });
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

	while (current != nullptr && (*current).getNextPtr() != nullptr)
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
			savePreviousPositions(game);
			game.previousFood = game.food;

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

void generateFood(const LinkedList& snake, Food& food)
{
	bool isSame = false;
	int column = 0, row = 0;

	do
	{
		const Node* current = snake.getHead();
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

void restartGame(GameData& game)
{
	//Reset snake length and initial position
	while (game.snake.getSize() != 0)
	{
		game.snake.removeBack();
	}
	initializeSnake(game.snake);
	savePreviousPositions(game);

	// Reset snake direction
	game.direction.x = 1;
	game.direction.y = 0;

	while (game.inputQueue.empty() == false)
	{
		game.inputQueue.pop();
	}

	// Reset accumulatedTime
	game.accumulatedTime = 0.0f;

	// Generate new coordinates for food
	generateFood(game.snake, game.food);
	game.previousFood = game.food;

	// Reset score
	game.score = 0;

	// reset Game State
	game.state = GameState::Playing;
}

void savePreviousPositions(GameData& game)
{
	game.previousPositions.clear();

	Node* current = game.snake.getHead();
	while (current != nullptr)
	{
		game.previousPositions.push_back({ (*current).getX(), (*current).getY() });
		current = (*current).getNextPtr();
	}
}
