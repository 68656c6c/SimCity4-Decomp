#include <algorithm>

// vertex of the base mesh
struct cBaseVertex_00755B60
{
	float x;
	float y;
	float z;
	unsigned int color;
};

// vertex of the side skirts
struct cSkirtVertex_00755B60
{
	float x;
	float y;
	float z;
	unsigned int color;
	float u;
	float v;
};

extern int DAT_00b4c74c_00755B60;                    // vertices along x (sides 0 and 2)
extern int DAT_00b4c750_00755B60;                    // vertices along z (sides 1 and 3)
extern cSkirtVertex_00755B60 *DAT_00b4c760[4][3];    // skirt vertices, three rows for each side
extern cBaseVertex_00755B60 *DAT_00b4c790_00755B60[4];        // base vertices of each side
extern float DAT_00b4be10[5][257];          // layer thickness along a side
extern float DAT_00b4be08_00755B60;                  // texture rows per height unit

#pragma code_seg(".text$00755B60")
void FUN_00755b60_00755B60(int side, int index, float height, float waterHeight)
{
	int bottomIndex = ((side & 1) ? DAT_00b4c750_00755B60 : DAT_00b4c74c_00755B60) + index;
	DAT_00b4c790_00755B60[side][bottomIndex].y = std::min(height, waterHeight);
	for (int row = 0; row < 2; ++row)
	{
		DAT_00b4c760[side][row][index].y = height;
		height -= DAT_00b4be10[row][index];
		if (height < 0.0f)
			height = 0.0f;
		DAT_00b4c760[side][row][bottomIndex].y = height;
	}
	DAT_00b4c760[side][2][index].y = height;
	DAT_00b4c760[side][2][index].v = (float)(DAT_00b4be08_00755B60 * height);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
