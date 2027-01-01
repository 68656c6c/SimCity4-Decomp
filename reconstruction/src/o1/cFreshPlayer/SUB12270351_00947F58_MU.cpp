// flags: o1
// Near misses of cFreshPlayer (see f138_leafld.cpp for the matching LoadPath/LoadFile).
// NEAR MISSES (not matching; kept for reference)
// cFreshPlayer (name from the Mac build; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cFreshScore), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. The member names below are inferred unless a remark says otherwise.
#include <string.h>
#include <stdlib.h>
#include <list>
#include <string.h>
#include <string>
#include "cRZCriticalSection.h"
#include "cRZFile.h"
#include "cRZTimer.h"
#include "cRZRandom.h"
#include "cBDDA72DDCellSide.h"
#include "cBDDA72DDPos.h"
#include "cGZPersistResourceKey.h"
#include "cI5B34F0AF.h"
#include "cFreshPlayer.h"

#pragma intrinsic(memset)

class cIDC1CF595;

class cFreshPlayer;

// the data record (constructor 0x0094585F, 0x4048 bytes)

#pragma code_seg(".text$00947F58")
void cFreshPlayer::Tick(uint32_t)
{
	static int32_t gTickA8;        // 0x00B634A8
	static uint32_t gTickNow;      // 0x00B634B4
	static int32_t gTickB8;        // 0x00B634B8
	static int32_t gTickBC;        // 0x00B634BC
	static int32_t gTickC0;        // 0x00B634C0
	static int32_t gTickCC;        // 0x00B634CC
	int32_t limitA = Unknown63();
	int32_t limitB = Unknown64();
	int32_t type = 0;
	if (loaded && started && !flag4090)
	{
		cRZCriticalSectionHolder lock(sLock);
		gTickCC++;
		static uint32_t gTickT0 = timer->GetElapsedTime();
		if ((int32_t)(timer->GetElapsedTime() - gTickT0) > 10000)
		{
			gTickCC = 0;
			gTickC0 = 0;
			gTickBC = 0;
			gTickA8 = 0;
			gTickB8 = 0;
			gTickT0 = timer->GetElapsedTime();
		}
		uint32_t now = timer->GetElapsedTime();
		gTickNow = now;
		int32_t px, py;
		while (now >= (uint32_t)FadeTime(value40))
		{
			if (now > 0x5265C00)
			{
				value40 = value3C = value44 = data->value34;
				timer->Restart();
				timer->GetElapsedTime();
				break;
			}
			gTickC0++;
			int32_t chance = 0;
			bool ok = false;
			if (value3C == data->value34 - 1 || value3C == data->value34 - 6)
			{
				if (CountChecked() >= limitA)
					ok = true;
				if (flag21)
					ok = false;
				if (data->snap == 0)
					ok = false;
				if (ok && GetCellToSubtract(px, py))
				{
					cells[px][py]->flag2D = true;
					type = cells[px][py]->cellData->type;
					if (type)
						chance = cells[px][py]->cellData->chance;
				}
			}
			int32_t diff = CountPlaying() - CountFlagged();
			if (value3C == data->value34 - 1 || value3C == data->value34 - 6)
			{
				ok = true;
				if (value4088 == 0)
					ok = false;
				if (diff >= limitB)
					ok = false;
				if (flag21)
					ok = false;
				if (fading)
					ok = false;
				if (ok && diff < limitB)
				{
					ok = FindBestCell(px, py, type);
					gTickBC++;
					if (!ok && type && chance == 0x13)
						ok = FindBestCell(px, py, type);
					if (!ok && type && chance == 0x13)
						ok = FindBestCell(px, py, type);
					if (!ok && diff < limitA)
					{
						ok = FindBestCell(px, py, type);
						gTickBC++;
					}
					if (ok)
					{
						cBDDA72DDCellObj *cell = cells[px][py];
						if (CalculateCellplayer3DPosition(cell))
						{
							gTickA8++;
							cell->SetData(data->cells[px][py]);
							cell->SetValue48((uint32_t)object4140.p);
							cell->Start();
							value64 = px;
							value68 = py;
						}
					}
				}
			}
			for (px = 0; px < data->width; px++)
			{
				for (py = 0; py < data->height; py++)
				{
					if (cells[px][py])
						cells[px][py]->Update();
				}
			}
			value3C++;
			if (value3C > data->value34)
				value3C = 1;
			value40++;
		}
	}
}

#pragma code_seg()
