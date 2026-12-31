// flags: o1
// NEAR MISSES (not matching; kept for reference)
// cClass3C1CF59E (name not known; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cFreshScore), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. All names below are inferred.
#include <string.h>
#include <stdlib.h>
#include <list>
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cRZRandom.h"
#include "cRZTimer.h"
#include "cBDDA72DDCellObj.h"
#include "cBDDA72DDPos.h"
#include "cBDDA72DDTriple.h"
#include "cFreshScore.h"
#include "cIBDDA72DDTarget.h"
#include "cIDC1CF595.h"
#include "cRZCriticalSection.h"
#include "cRZPathParts.h"

#pragma intrinsic(memset)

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

class cClass3C1CF59E;
typedef void (*FaderCallback)(cClass3C1CF59E *owner);

// the fade thread object (constructor 0x00932C23, 0x28 bytes, vtable 0x00AD1F14)
class cBDDA72DDFader
{
public:
	cBDDA72DDFader();
	virtual ~cBDDA72DDFader();
	virtual void SetInterval(uint32_t ms);
	virtual void Unused02();
	virtual void Unused03();
	virtual void Unused04();
	virtual void Start(int32_t steps, uint32_t);
	virtual void Unused06();
	virtual void Stop();
	virtual void Unused08();
	virtual void Unused09();
	virtual void SetCallback(FaderCallback callback, cClass3C1CF59E *owner);
private:
	uint8_t data[0x24];
};

// one entry of the data record's grid

// the data record (constructor 0x0094585F, 0x4048 bytes)

class cClass3C1CF59E : public cIDC1CF595, public cIBDDA72DDTarget
{
public:
	cClass3C1CF59E();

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
	virtual bool PickFreeCell(int32_t &outX, int32_t &outY);
	virtual void StopCell(int32_t x, int32_t y);
	virtual bool StartCell(int32_t x, int32_t y);
	virtual int32_t RateCell(int32_t cellX, int32_t cellY, int32_t type);
	virtual int32_t CountPlaying();
	virtual int32_t CountFlagged();
	virtual int32_t CountChecked();
	virtual bool Recount();
	virtual int32_t Unknown63();
	virtual int32_t Unknown64();

	static void FadeCallback(cClass3C1CF59E *owner);   // 0x00948321

protected:
	int32_t FadeTime(int32_t value);        // 0x009475FB
	void FadeStep();                        // 0x0094761C
	void UpdateCounts();                    // 0x009476C3
	bool CanStart(cBDDA72DDCellObj *cell);  // 0x00947AD9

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
	cRZAutoRefCountW3<cIGZUnknown> object4140;   // +0x4140
};

struct sStr
{
	void *vt;
	std::string s;
	uint32_t rc;
	sStr(const std::string &o);
	sStr(const sStr &o, uint32_t pos = 0, uint32_t cnt = (uint32_t)-1);
};
struct sData5C { bool Load(sStr path); };

#pragma code_seg(".text$00948CB4")
bool cClass3C1CF59E::LoadPath(const cIGZString &path)
{
	cRZPathParts parts((const cRZString &)path);
	cRZString dir(parts.GetDirectory());
	cRZString file(parts.GetNameAndExtension());
	return LoadFile(dir, file);
}


#pragma code_seg(".text$00948D5F")
bool cClass3C1CF59E::LoadFile(const cRZString &directory, const cRZString &fileName)
{
	data = new cFreshScore;
	sStr path((std::string)(directory + fileName));
	((sData5C *)data)->Load(path);
	return SetDataAndName(data, directory);
}

