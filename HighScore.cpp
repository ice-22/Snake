#include "HighScore.h"

#include <fstream>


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
