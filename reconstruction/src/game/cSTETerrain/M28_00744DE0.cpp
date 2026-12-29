typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4  FUN_00747ce0(undefined4 arg1, undefined4 arg2, undefined4 *arg3);
void __fastcall FUN_00747da0(int arg1);
undefined1  ReadBrushUIProperties_00747DE0(undefined4 arg1, int arg2);
void  FUN_00749f50(int arg1, int arg2);
int FUN_005fd480(...);
int FUN_0090cf63(...);

undefined4  FUN_00747ce0(undefined4 arg1, undefined4 arg2, undefined4 *arg3);

// The part of the water simulation grid that 00744DE0 and 00747720 use (names inferred, offsets from the binary).
struct sWaterCell { float level; char pad_0x04[0x20]; };
struct sWaterCells { char pad_0x00[0x18]; sWaterCell *cells; };
struct sWaterRect { int left, top, right, bottom; };

class cWaterGrid
{
public:
	void CopyLevels(const sWaterRect *area);   // 0x00744DE0
	void Step();                               // 0x007467F0
	void StartFlood();                       // 0x00747720

private:
	char pad_0x00[0x24];
	sWaterCells *mCells;          // +0x24
	char pad_0x28[0x38 - 0x28];
	int mWidth;                   // +0x38
	char pad_0x3c[0x40 - 0x3c];
	sWaterRect mArea;             // +0x40
	char pad_0x50[0xd4 - 0x50];
	bool mActive;                 // +0xd4
	char pad_0xd5[0xe0 - 0xd5];
	float *mLevels;               // +0xe0
	char pad_0xe4[0x19c - 0xe4];
	sWaterRect mSource;           // +0x19c
	int mStep;                    // +0x1ac
};

#pragma code_seg(".text$00744DE0")
void cWaterGrid::CopyLevels(const sWaterRect *area)
{
	for (int y = area->top; y <= area->bottom; y++)
	{
		int x = area->left;
		int index = mWidth * y + x;
		for (; x <= area->right; x++, index++)
			mLevels[index] = mCells->cells[index].level;
	}
}

#pragma code_seg(".text$00747720")
void cWaterGrid::StartFlood()
{
	CopyLevels(&mArea);
	mStep = 0;
	mSource.top = 20;
	mSource.left = 20;
	mSource.right = 40;
	mSource.bottom = 40;
	for (int y = 20; y < mSource.bottom; y++)
	{
		int index = mWidth * y + mSource.left;
		for (int x = mSource.left; x < mSource.right; x++, index++)
			mCells->cells[index].level += 500.0f;
	}
	mActive = true;
	Step();
}

#pragma code_seg(".text$00747DA0")
void __fastcall FUN_00747da0(int arg1)
{
  if (*(int *)(arg1 + 0x40) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x40));
  }
  if (*(int *)(arg1 + 0x1c) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x1c));
  }
  if (*(int *)(arg1 + 0x10) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x10));
  }
  return;
}

#pragma code_seg(".text$00747DE0")
undefined1  ReadBrushUIProperties_00747DE0(undefined4 arg1, int arg2)
{
  char c1;
  
  c1 = FUN_00747ce0(arg1,0xaa2ed800,(undefined4 *)(arg2 + 0x38));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x38) = 0xea3169e6;
    *(undefined4 *)(arg2 + 0x3c) = 2;
  }
  c1 = FUN_00747ce0(arg1,0xaa2ed801,(undefined4 *)(arg2 + 0x40));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x40) = 0xea3169e6;
    *(undefined4 *)(arg2 + 0x44) = 1;
  }
  c1 = FUN_00747ce0(arg1,0xaa2ed802,(undefined4 *)(arg2 + 0x48));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x48) = 0xea3169e6;
    *(undefined4 *)(arg2 + 0x4c) = 4;
  }
  c1 = FUN_00747ce0(arg1,0xaa2ed803,(undefined4 *)(arg2 + 0x50));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x50) = 0xea3169e6;
    *(undefined4 *)(arg2 + 0x54) = 3;
  }
  c1 = FUN_005fd480(arg1,0xaa2ed804,(undefined4 *)(arg2 + 0x58));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x58) = 0x71e5700;
  }
  c1 = FUN_005fd480(arg1,0xaa2ed805,(undefined4 *)(arg2 + 0x5c));
  if (c1 == '\0') {
    *(undefined4 *)(arg2 + 0x5c) = 0x71e5705;
  }
  return 1;
}

#pragma code_seg(".text$00749F50")
void  FUN_00749f50(int arg1, int arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 0x4c) {
    if (*(int *)(arg1 + 0x40) != 0) {
      FUN_0090cf63(*(int *)(arg1 + 0x40));
    }
    if (*(int *)(arg1 + 0x1c) != 0) {
      FUN_0090cf63(*(int *)(arg1 + 0x1c));
    }
    if (*(int *)(arg1 + 0x10) != 0) {
      FUN_0090cf63(*(int *)(arg1 + 0x10));
    }
  }
  return;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSTETerrain/M28_00744DE0.cpp
// merge-vas: 00747720
