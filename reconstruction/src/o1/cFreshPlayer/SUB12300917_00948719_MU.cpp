// flags: o1
// cClass3C1CF59E (cFreshPlayer in the Mac build; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cFreshScore), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. All names below are inferred.
#include <list>
#include "cRZString.h"
#include "cRZRandom.h"
#include "cBDDA72DDTriple.h"
#include "cIBDDA72DDTarget.h"
#include "cIDC1CF595.h"
#include "cFreshScore.h"
#include "cBDDA72DDPos.h"
#include "cIBDDA72DDCell.h"
#include "cBDDA72DDCellObj.h"

class cRZTimer;
class cBDDA72DDFader;

// one entry of the data record's grid

class cClass3C1CF59E : public cIDC1CF595, public cIBDDA72DDTarget
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool LoadFromId(const cBDDA72DDTriple &key);
	virtual bool Init();
	virtual bool Load(const cIGZString &path, uint32_t key);
	virtual cFreshScore *GetData(uint32_t key);
	virtual bool Shutdown();
	virtual bool Start();
	virtual bool IsStarted();
	virtual bool Stop();
	virtual bool SetVolume(uint32_t volume);
	virtual bool FadeTo(uint32_t time, int32_t volume, bool stopAfter);
	virtual bool SetX(uint32_t x);
	virtual bool SetY(uint32_t y);
	virtual bool SetValue34(uint32_t value);
	virtual bool SetValue4088(uint32_t value);
	virtual bool SetValue24(uint32_t value);
	virtual uint32_t GetX();
	virtual uint32_t GetY();
	virtual uint32_t GetValue34();
	virtual bool SetFlag21(bool flag);
	virtual int32_t GetFirstColumn();
	virtual int32_t GetLastColumn();
	virtual int32_t GetFirstRow();
	virtual int32_t GetLastRow();
	virtual cBDDA72DDCellObj *GetCell(int32_t x, int32_t y, uint32_t);
	virtual bool SetSeed(uint32_t seed);
	virtual bool SetFlag40BC(bool flag);
	virtual bool SetValues40A4(int32_t a, int32_t b);
	virtual bool SetMode40B4(uint32_t mode);
	virtual bool SetMode40B8(uint32_t mode);
	virtual bool SetGridFlag(uint32_t row, uint32_t col, bool flag);
	virtual bool SetGridValues(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c);
	virtual void SetTriple(const cBDDA72DDTriple &value);
	virtual const cBDDA72DDTriple &GetTriple();
	virtual void SetObject4140(cIGZUnknown *object);

	virtual void OnTick(uint32_t);

	// introduced here (slots 37-64)
	virtual ~cClass3C1CF59E();
	virtual bool LoadPath(const cIGZString &path);
	virtual bool LoadFile(const cRZString &directory, const cRZString &name);
	virtual bool SetDataAndName(cFreshScore *data, const cRZString &name);
	virtual bool StartWithVolume(uint32_t volume);
	virtual void StopFade();
	virtual bool SetVolumeUnlocked(uint32_t volume);
	virtual bool Unknown44(uint32_t);
	virtual uint32_t GetValue30();
	virtual bool GetName(cRZString &name);
	virtual bool SetRadius(uint32_t x, uint32_t y);
	virtual bool GetRadius(uint32_t &x, uint32_t &y);
	virtual void SetValue408C(uint32_t value);
	virtual void SetFlag4090(bool flag);
	virtual void SetValues6C(uint32_t a, uint32_t b);
	virtual bool IsInRange(int32_t x, int32_t y);
	virtual bool StopUnlocked();
	virtual bool FindBestCell(int32_t &outX, int32_t &outY, int32_t type);
	virtual bool GetCellToSubtract(int32_t &outX, int32_t &outY);
	virtual void StopCell(int32_t x, int32_t y);
	virtual bool StartCell(int32_t x, int32_t y);
	virtual int32_t RateCell(int32_t cellX, int32_t cellY, int32_t type);
	virtual int32_t CountPlaying();
	virtual int32_t CountFlagged();
	virtual int32_t CountChecked();
	virtual bool Recount();
	virtual int32_t Unknown63();
	virtual int32_t Unknown64();

protected:
	bool loaded;                            // +0x08
	int32_t refCount;                       // +0x0C
	cRZRandom *random;                      // +0x10
	uint32_t volume;                        // +0x14
	cRZTimer *timer;                        // +0x18
	cFreshScore *data;                   // +0x1C
	bool started;                           // +0x20
	bool flag21;                            // +0x21
	uint32_t value24;                       // +0x24
	int32_t y;                              // +0x28
	int32_t x;                              // +0x2C
	uint32_t value30;                       // +0x30
	uint32_t value34;                       // +0x34
	int32_t cellCount;                      // +0x38
	int32_t value3C;                        // +0x3C
	int32_t value40;                        // +0x40
	int32_t value44;                        // +0x44
	uint32_t value48;                       // +0x48
	uint32_t value4C;                       // +0x4C
	int32_t typeCount;                      // +0x50
	int32_t radiusY;                        // +0x54
	int32_t radiusX;                        // +0x58
	int32_t value5C;                        // +0x5C
	int32_t value60;                        // +0x60
	int32_t value64;                        // +0x64
	int32_t value68;                        // +0x68
	uint32_t value6C;                       // +0x6C
	uint32_t value70;                       // +0x70
	cBDDA72DDCellObj *cells[64][64];        // +0x74
	cRZString name;                         // +0x4074
	int32_t value4088;                      // +0x4088
	uint32_t value408C;                     // +0x408C
	bool flag4090;                          // +0x4090
	bool fading;                            // +0x4091
	cBDDA72DDFader *fader;                  // +0x4094
	int32_t fadeStep;                       // +0x4098
	int32_t fadeTarget;                     // +0x409C
	bool stopAfterFade;                     // +0x40A0
	int32_t value40A4;                      // +0x40A4
	int32_t value40A8;                      // +0x40A8
	uint32_t lastRow;                       // +0x40AC
	uint32_t lastColumn;                    // +0x40B0
	uint32_t mode40B4;                      // +0x40B4
	uint32_t mode40B8;                      // +0x40B8
	bool flag40BC;                          // +0x40BC
	bool gridFlags[3][3];                   // +0x40BD
	int32_t gridA[3][3];                    // +0x40C8
	int32_t gridB[3][3];                    // +0x40EC
	int32_t gridC[3][3];                    // +0x4110
	cBDDA72DDTriple triple;                 // +0x4134
	cIGZUnknown *object4140;                // +0x4140
};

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
bool cClass3C1CF59E::FindBestCell(int32_t &outX, int32_t &outY, int32_t type)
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
// submitted: alfrothull; model claude-opus-5-6
