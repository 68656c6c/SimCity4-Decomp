// flags: o1
// cFreshPlayer (cFreshPlayer in the Mac build; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cFreshScore), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. The member names below are inferred unless a remark says otherwise.
#include <list>
#include "cRZString.h"
#include "cRZRandom.h"
#include "cGZPersistResourceKey.h"
#include "cI5B34F0AF.h"
#include "cIDC1CF595.h"
#include "cFreshScore.h"
#include "cBDDA72DDPos.h"
#include "cIBDDA72DDCell.h"
#include "cBDDA72DDCellObj.h"
#include "cFreshPlayer.h"

class cRZTimer;

// one entry of the data record's grid

// Reduces one byte of a random number (bits 0 to 7 or 8 to 15) to an index below count.
// codegen-only: one helper for both bytes; known only from the bytes
inline int32_t RandomIndex(int32_t random, bool secondByte, int32_t count)
{
	int32_t byte = (secondByte ? random >> 8 : random) & 0xFF;
	return byte % count;
}

// Picks a playing cell (Check) that is not marked to end yet (flag2D); the caller marks it. The search goes first from
// a random cell on through the whole grid outside the listener's range, then picks at random among those inside it
// whose chance is not 20.
// The two arrays are never freed, as in the original.
#pragma code_seg(".text$00947220")
bool cFreshPlayer::GetCellToSubtract(int32_t &outX, int32_t &outY)
{
	int32_t start = random->RandomUint32Uniform();
	int32_t firstColumn = RandomIndex(start, true, data->width);
	int32_t firstRow = RandomIndex(start, false, data->height);
	for (outX = firstColumn; outX < data->width; outX++)
	{
		for (outY = firstRow; outY < data->height; outY++)
		{
			if (cells[outX][outY]->Check() && !IsInRange(outX, outY) && !cells[outX][outY]->flag2D)
				return true;
		}
		for (outY = 0; outY < firstRow; outY++)
		{
			if (cells[outX][outY]->Check() && !IsInRange(outX, outY) && !cells[outX][outY]->flag2D)
				return true;
		}
	}
	for (outX = 0; outX < firstColumn; outX++)
	{
		for (outY = firstRow; outY < data->height; outY++)
		{
			if (cells[outX][outY]->Check() && !IsInRange(outX, outY) && !cells[outX][outY]->flag2D)
				return true;
		}
		for (outY = 0; outY < firstRow; outY++)
		{
			if (cells[outX][outY]->Check() && !IsInRange(outX, outY) && !cells[outX][outY]->flag2D)
				return true;
		}
	}

	firstColumn = x - radiusX;
	firstRow = y - radiusY;
	if (firstColumn < 0)
		firstColumn = 0;
	if (firstRow < 0)
		firstRow = 0;
	int32_t lastColumn = radiusX + x;
	int32_t lastRow = radiusY + y;
	if (lastColumn >= data->width)
		lastColumn = data->width - 1;
	if (lastRow >= data->height)
		lastRow = data->height - 1;
	int32_t size = (lastRow - firstRow + 1) * (lastColumn - firstColumn + 1);
	int32_t *xs = new int32_t[size];
	int32_t *ys = new int32_t[size];
	uint32_t count = 0;
	for (outX = firstColumn; outX <= lastColumn; outX++)
	{
		for (outY = firstRow; outY <= lastRow; outY++)
		{
			if (cells[outX][outY]->Check() && cells[outX][outY]->cellData->chance != 20 && !cells[outX][outY]->flag2D)
			{
				xs[count] = outX;
				ys[count] = outY;
				count++;
			}
		}
	}
	if (count == 0)
		return false;
	uint32_t pick = random->RandomUint32Uniform() % count;
	outX = xs[pick];
	outY = ys[pick];
	return true;
}
#pragma code_seg()
