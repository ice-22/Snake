#pragma once

#include <cstddef>

// Global game constants:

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
