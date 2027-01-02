#ifndef SC4_CFRESHPLAYER_H
#define SC4_CFRESHPLAYER_H
// cFreshPlayer, from src/o1/cFreshPlayer/SndLeafPlayer.cpp
// The class name is the original one (Mac build, among others 0x00947220 GetCellToSubtract; the class tables wrongly put its vtable 0x00AD4B48 at cFreshDimensionPlayer). The names of the members are ours unless a remark says otherwise; the class ID is 0x3C1CF59E.

#include <list>
#include "gzcom.h"
#include "cBDDA72DDCellObj.h"
#include "cBDDA72DDPos.h"
#include "cFreshScore.h"
#include "cGZPersistResourceKey.h"
#include "cI5B34F0AF.h"
#include "cIDC1CF595.h"
#include "cIGZString.h"
#include "cRZCallbackTimer.h"
#include "cRZCriticalSection.h"
#include "cRZRandom.h"
#include "cRZString.h"
#include "cRZTimer.h"

template <class T> class cRZAutoRefCountW3
{
public:
	cRZAutoRefCountW3() : p(0) {}
	~cRZAutoRefCountW3()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCountW3 &operator=(T *q)
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

// one entry of the data record's grid
struct cBDDA72DDCellData
{
	uint8_t pad[0x40];
	int32_t chance;         // +0x40
	uint8_t pad44[0x18];
	int32_t type;           // +0x5C
	uint32_t pad60;
	std::list<cBDDA72DDPos> linked;   // +0x64
};

class cFreshPlayer : public cIDC1CF595, public cI5B34F0AF
{
public:
	cFreshPlayer();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool LoadScore(const cIGZString &path, uint32_t key);
	virtual cFreshScore *GetScore(uint32_t key);
	virtual bool Shutdown();
	virtual bool Play();
	virtual bool IsStarted();
	virtual bool Stop();
	virtual bool SetVolume(uint32_t volume);
	virtual bool FadeVolume(uint32_t time, int32_t volume, bool stopAfter);
	virtual bool SetYPos(uint32_t y);
	virtual bool SetXPos(uint32_t x);
	virtual bool SetZoom(uint32_t value);
	virtual bool SetPlayPercent(uint32_t value);
	virtual bool SetTempo(uint32_t value);
	virtual uint32_t GetX();
	virtual uint32_t GetY();
	virtual uint32_t GetValue34();
	virtual bool SetFlag21(bool flag);
	virtual int32_t GetFirstColumn();
	virtual int32_t GetLastColumn();
	virtual int32_t GetFirstRow();
	virtual int32_t GetLastRow();
	virtual cBDDA72DDCellObj *GetCellPlayer(int32_t x, int32_t y, uint32_t);
	virtual bool Reseed(uint32_t seed);
	virtual bool SetFlag40BC(bool flag);
	virtual bool SetValues40A4(int32_t a, int32_t b);
	virtual bool SetMode40B4(uint32_t mode);
	virtual bool SetMode40B8(uint32_t mode);
	virtual bool SetGridFlag(uint32_t row, uint32_t col, bool flag);
	virtual bool SetDivision3DPosition(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c);
	virtual void SetKey(const cGZPersistResourceKey &value);
	virtual const cGZPersistResourceKey &GetKey();
	virtual void SetObject4140(cIGZUnknown *object);

	virtual void Tick(uint32_t);

	// introduced here (slots 37-64)
	virtual ~cFreshPlayer();
	virtual bool LoadPath(const cIGZString &path);
	virtual bool LoadFile(const cRZString &directory, const cRZString &name);
	virtual bool Init(cFreshScore *data, const cRZString &name);
	virtual bool Init(const cGZPersistResourceKey &key);            // slot 3
	virtual bool Init();                                            // slot 4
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
	virtual bool StopNoLock();
	virtual bool GetCellToAdd(int32_t &outX, int32_t &outY, int32_t type);
	virtual bool GetCellToSubtract(int32_t &outX, int32_t &outY);
	virtual void StopCell(int32_t x, int32_t y);
	virtual bool ToggleCell(int32_t x, int32_t y);
	virtual int32_t RateCell(int32_t cellX, int32_t cellY, int32_t type);
	virtual int32_t CountPlaying();
	virtual int32_t CountFlagged();
	virtual int32_t CountChecked();
	virtual bool Recount();
	virtual int32_t Unknown63();
	virtual int32_t Unknown64();

	static void FadeCallback(void *owner);   // 0x00948321

protected:
	int32_t FadeTime(int32_t value);        // 0x009475FB
	void FadeStep();                        // 0x0094761C
	void UpdatePlayerInfo();                // 0x009476C3
	bool CalculateCellplayer3DPosition(cBDDA72DDCellObj *cell);  // 0x00947AD9

	static cRZCriticalSection sLock;        // 0x00B634AC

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
	cRZCallbackTimer *fader;                  // +0x4094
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
	cGZPersistResourceKey triple;                 // +0x4134
	cRZAutoRefCountW3<cIGZUnknown> object4140;   // +0x4140
};

#endif
