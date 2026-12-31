#include "Menu.h"

#include <raylib.h>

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
	navigateMenu(selectedOption, 3);

	if (IsKeyPressed(KEY_ENTER))
	{
		if (selectedOption == 0)
		{
			state = GameState::Restarting;
		}
		else if (selectedOption == 1)
		{
			state = GameState::Settings;
			selectedOption = 0;
		}
		else if (selectedOption == 2)
		{
			state = GameState::Quit;
		}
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

void handleSettingsMenuInput(int& selectedOption, MovementStyle& movementStyle, GameState& state)
{
	navigateMenu(selectedOption, 2);

	if (IsKeyPressed(KEY_ENTER))
	{
		if (selectedOption == 0)
		{
			if (movementStyle == MovementStyle::Classic)
			{
				movementStyle = MovementStyle::Smooth;
			}
			else
			{
				movementStyle = MovementStyle::Classic;
			}
		}
		else if (selectedOption == 1)
		{
			state = GameState::MainMenu;
			selectedOption = 1;
		}
	}
}
