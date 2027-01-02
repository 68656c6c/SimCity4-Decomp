#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$0064C470")
void cSC4PowerPoleOccupant::CreateWalls()
{
	for (int k = 0; k < 2; k++)
		walls[k].clear();
	int sides[4][2] = { {2, 3}, {3, 0}, {0, 1}, {1, 2} };     // the two sides that face the camera in each rotation
	int corners[4][2] = { {0, 1}, {3, 0}, {2, 3}, {1, 2} };   // the corners of each side
	int first = sides[rotation][0];
	int second = sides[rotation][1];
	AddWallQuad(corners[first][0], corners[first][1], walls[0]);
	AddWallQuad(corners[second][0], corners[second][1], walls[1]);
}
#pragma code_seg()
