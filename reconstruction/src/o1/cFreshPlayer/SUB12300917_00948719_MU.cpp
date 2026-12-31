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

// Finds the cell with the best rating for the type inside the listener's range, starting at a random cell.
// cFreshPlayer::GetCellToAdd in the Mac build. As in the original, nothing uses the results of IsInRange, IsPlaying and
// size, and the candidate list stays empty.
#pragma code_seg(".text$00948719")
bool cFreshPlayer::FindBestCell(int32_t &outX, int32_t &outY, int32_t type)
{
	int32_t best = 0;
	std::list<uint32_t> candidates;
	int32_t start = random->RandomUint32Uniform();
	int32_t firstColumn = GetFirstColumn();
	int32_t firstRow = GetFirstRow();
	int32_t lastColumn = GetLastColumn();
	int32_t lastRow = GetLastRow();
	int32_t startX = RandomIndex(start, true, 2 * radiusX + 1) + x - radiusX;
	int32_t startY = RandomIndex(start, false, 2 * radiusY + 1) + y - radiusY;
	if (startX < 0)
		startX = 0;
	if (startY < 0)
		startY = 0;
	if (startX >= data->width)
		startX = data->width - 1;
	if (startY >= data->height)
		startY = data->height - 1;
	int32_t i, j;
	for (i = startX; i <= lastColumn; i++)
	{
		for (j = startY; j <= lastRow; j++)
		{
			IsInRange(i, j);
			int32_t rating = RateCell(i, j, type);
			if (rating > best)
			{
				outX = i;
				outY = j;
				best = rating;
				cells[i][j]->IsPlaying();
			}
		}
		for (j = firstRow; j < startY; j++)
		{
			IsInRange(i, j);
			int32_t rating = RateCell(i, j, type);
			if (rating > best)
			{
				outX = i;
				outY = j;
				best = rating;
				cells[i][j]->IsPlaying();
			}
		}
	}
	for (i = firstColumn; i < startX; i++)
	{
		for (j = startY; j <= lastRow; j++)
		{
			IsInRange(i, j);
			int32_t rating = RateCell(i, j, type);
			if (rating > best)
			{
				outX = i;
				outY = j;
				best = rating;
				cells[i][j]->IsPlaying();
			}
		}
		for (j = firstRow; j < startY; j++)
		{
			IsInRange(i, j);
			int32_t rating = RateCell(i, j, type);
			if (rating > best)
			{
				outX = i;
				outY = j;
				best = rating;
				cells[i][j]->IsPlaying();
			}
		}
	}
	if (type == 3 && best < 2)
		candidates.size();
	return best != 0;
}
#pragma code_seg()
