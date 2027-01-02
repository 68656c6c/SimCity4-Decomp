// flags: o1
// cClassBDDA72DD (name not known; class ID 0xBDDA72DD, created by director
// 0xFD53FF17, 0x190 bytes, constructor 0x00949902): a refcounted manager of
// child objects kept in a map. It is its own interface 0xDDDA72F1 (vtable
// 0x00AD4CF4) plus interface 0xDC1CF595 (+4, vtable 0x00AD4C60, 37 slots) and
// a four-slot interface at +8 (vtable 0x00AD4C4C) that it registers with the
// 0x23CECBA0 service while started. It owns a cRZTimer-like clock (+0xE8,
// rdtsc based) and a cRZRandom (+0x118); several setters push a value to every
// child and then recompute (0x00949D19). All names below are inferred.
#include <map>
#include <list>
#include <string.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZTimer.h"
#include "cRZRandom.h"
#include "cIGZCOM.h"
#include "cGZPersistResourceKey.h"
#include "cI5B34F0AF.h"
#include "cISndService.h"
#include "cIDC1CF595.h"
#include "cIBDDA72DDCell.h"

#pragma intrinsic(memset)

class cIDC1CF595;

cISndService *GetService913C9E();  // 0x00913C9E (the cached 0x23CECBA0 service)

cIGZCOM *GZCOM();   // 0x0090DDF1

template <class T> class cRZAutoRefCountW3
{
public:
	cRZAutoRefCountW3() : p(0) {}
	cRZAutoRefCountW3(const cRZAutoRefCountW3 &other);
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
	cRZAutoRefCountW3 &operator=(const cRZAutoRefCountW3 &other)
	{
		if (&other != this)
		{
			T *old = p;
			T *q = other.p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	void **AsPPVoid()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
	T *p;
};

// what the inner object of a cell implements
class cIBDDA72DDInner : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual uint32_t GetWeight() = 0;                   // +0x38
};

class cIDDDA72F1 : public cIGZUnknown
{
public:
	virtual cIDC1CF595 *AsIDC1CF595() = 0;
	virtual bool SetScoreEnabled(uint32_t key, bool enabled) = 0;
};

class cClassBDDA72DD : public cIDDDA72F1, public cIDC1CF595, public cI5B34F0AF
{
public:
	cClassBDDA72DD();
	virtual ~cClassBDDA72DD();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIDC1CF595 *AsIDC1CF595();
	virtual bool SetScoreEnabled(uint32_t key, bool enabled);

	virtual bool Init(const cGZPersistResourceKey &key);
	virtual bool Init();
	virtual bool LoadScore(const cIGZString &path, uint32_t key);
	virtual cIGZUnknown *GetScore(uint32_t key);
	virtual bool Shutdown();
	virtual bool Play();
	virtual bool IsStarted();
	virtual bool Stop();
	virtual bool SetVolume(uint32_t volume);
	virtual bool FadeVolume(uint32_t, int32_t, bool flag);
	virtual bool SetYPos(uint32_t value);
	virtual bool SetXPos(uint32_t value);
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
	virtual cIBDDA72DDCell *GetCellPlayer(int32_t x, int32_t y, uint32_t);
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

	// introduced here (primary vtable slots 6-8)
	virtual bool SetValue144(uint32_t value);
	virtual uint32_t GetValue144();
	virtual void SetFlag16C(bool flag);

protected:
	bool CalculateCellplayer3DPosition(cIBDDA72DDCell *cell);   // 0x00948F62
	bool UpdateCellPlayerMap();   // 0x00949D19

	typedef std::map<uint32_t, cRZAutoRefCountW3<cIDC1CF595> > ChildMap;
	typedef std::map<uint32_t, cRZAutoRefCountW3<cIGZUnknown> > Child24Map;
	typedef std::map<int32_t, cIBDDA72DDCell *> CellMap;
	typedef std::list<cIBDDA72DDCell *> CellList;

	bool flag0C;                                   // +0x0C
	int32_t refCount;                              // +0x10
	cRZAutoRefCountW3<cISndService> service;    // +0x14
	ChildMap children;                             // +0x18
	Child24Map map24;                              // +0x24
	std::map<uint32_t, bool> flags30;              // +0x30
	CellMap cells;                                 // +0x3C
	std::map<int32_t, cIBDDA72DDInner *> inners;   // +0x48
	CellList playing;                              // +0x54
	uint32_t mode58;                               // +0x58
	uint32_t mode5C;                               // +0x5C
	bool flag60;                                   // +0x60
	bool gridFlags[3][3];                          // +0x61
	int32_t gridA[3][3];                           // +0x6C
	int32_t gridB[3][3];                           // +0x90
	int32_t gridC[3][3];                           // +0xB4
	int32_t valueD8;                               // +0xD8
	int32_t valueDC;                               // +0xDC
	uint32_t lastRow;                              // +0xE0
	uint32_t lastColumn;                           // +0xE4
	cRZTimer timer;                                // +0xE8
	uint32_t startTime;                            // +0x100
	uint32_t lastTime;                             // +0x104
	uint32_t cellCount;                            // +0x108
	uint32_t totalWeight;                          // +0x10C
	uint32_t enabledChildren;                      // +0x110
	uint32_t value114;                             // +0x114
	cRZRandom random;                              // +0x118
	uint32_t value130;                             // +0x130
	bool started;                                  // +0x134
	bool flag135;                                  // +0x135
	uint32_t volume;                             // +0x138
	uint32_t y;                             // +0x13C
	uint32_t x;                             // +0x140
	uint32_t value144;                             // +0x144
	uint32_t value148;                             // +0x148
	uint32_t value14C;                             // +0x14C
	uint32_t value150;                             // +0x150
	uint32_t value154;                             // +0x154
	uint32_t value158;                             // +0x158
	uint32_t value15C;                             // +0x15C
	uint32_t value160;                             // +0x160
	uint32_t value164;                             // +0x164
	uint32_t value168;                             // +0x168
	bool flag16C;                                  // +0x16C
	bool flag16D;                                  // +0x16D
	uint32_t value170;                             // +0x170
	uint32_t value174;                             // +0x174
	uint32_t value178;                             // +0x178
	bool flag17C;                                  // +0x17C
	cGZPersistResourceKey triple;                        // +0x180
	uint32_t pad18C;
};

#pragma code_seg(".text$00949902")
cClassBDDA72DD::cClassBDDA72DD()
	: flag0C(false), refCount(0),
	  mode58(2), mode5C(2), flag60(true),
	  valueD8(100), valueDC(1000), lastRow(0), lastColumn(0),
	  timer(4), cellCount(0), totalWeight(0), enabledChildren(0),
	  random(-1), value130(0), started(false), flag135(false),
	  volume(0), y(0), x(0), value144(0), value148(0), value14C(0),
	  value150(0), value154(0), value158(0), value15C(0), value160(0), value164(0), value168(0), flag16C(false), flag16D(false),
	  value170(0), value174(0), value178(0), flag17C(false)
{
	memset(gridFlags, 0, sizeof(gridFlags));
	gridFlags[1][0] = true;
	gridFlags[0][1] = true;
	gridFlags[2][1] = true;
	gridFlags[1][2] = true;
	for (uint32_t row = 0; row < mode58 + 1; row++)
	{
		for (uint32_t col = 0; col < mode5C + 1; col++)
		{
			gridA[row][col] = valueD8 * (row - 1);
			gridB[row][col] = 0;
			gridC[row][col] = valueD8 * (1 - col);
		}
	}
}

#pragma code_seg(".text$00949BC7")
cClassBDDA72DD::~cClassBDDA72DD()
{
}

#pragma code_seg(".text$00948E63")
uint32_t cClassBDDA72DD::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$00948E7A")
bool cClassBDDA72DD::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 1)
		*outPtr = static_cast<cIGZUnknown *>(static_cast<cIDDDA72F1 *>(this));
	else if (iid == 0xDDDA72F1)
		*outPtr = static_cast<cIDDDA72F1 *>(this);
	else if (iid == 0xDC1CF595)
		*outPtr = static_cast<cIDC1CF595 *>(this);
	else
		return false;
	AddRef();
	return true;
}

#pragma code_seg(".text$00948EBB")
bool cClassBDDA72DD::FadeVolume(uint32_t, int32_t, bool flag)
{
	flag17C = flag;
	flag16D = true;
	return true;
}

#pragma code_seg(".text$00948ED1")
bool cClassBDDA72DD::SetGridFlag(uint32_t row, uint32_t col, bool flag)
{
	if (row < 3 && col < 3)
	{
		gridFlags[row][col] = flag;
		return true;
	}
	return false;
}

#pragma code_seg(".text$00948EFB")
bool cClassBDDA72DD::SetDivision3DPosition(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c)
{
	if (row < 3 && col < 3)
	{
		gridA[row][col] = a;
		gridB[row][col] = b;
		gridC[row][col] = c;
		return true;
	}
	return false;
}

#pragma code_seg(".text$00948F38")
bool cClassBDDA72DD::SetMode40B4(uint32_t mode)
{
	if (mode >= 3)
		return false;
	mode58 = mode;
	return true;
}

#pragma code_seg(".text$00948F4D")
bool cClassBDDA72DD::SetMode40B8(uint32_t mode)
{
	if (mode >= 3)
		return false;
	mode5C = mode;
	return true;
}

#pragma code_seg(".text$009490E6")
bool cClassBDDA72DD::Init()
{
	service = GetService913C9E();
	return service != 0;
}

#pragma code_seg(".text$00949100")
bool cClassBDDA72DD::Play()
{
	if (!started)
	{
		service->RegisterTarget(static_cast<cI5B34F0AF *>(this), 0xFA);
		timer.Reset();
		timer.Restart();
		lastTime = startTime = timer.GetElapsedTime();
		started = true;
	}
	return true;
}

#pragma code_seg(".text$0094915A")
bool cClassBDDA72DD::Stop()
{
	if (started)
	{
		service->UnregisterTarget(static_cast<cI5B34F0AF *>(this));
		started = false;
	}
	return true;
}

#pragma code_seg(".text$00949222")
bool cClassBDDA72DD::SetVolume(uint32_t newVolume)
{
	volume = newVolume;
	for (CellList::iterator it = playing.begin(); it != playing.end(); ++it)
	{
		if (*it)
			(*it)->SetVolume(volume);
	}
	return true;
}

// (Shutdown, 0x00949ADE "return true", and SetObject4140, 0x00949B73, are code
// the original shares with other classes; other sources define that code, so
// both are only declared here)

#pragma code_seg(".text$00949AE1")
bool cClassBDDA72DD::IsStarted()
{
	return started;
}

#pragma code_seg(".text$00949AE8")
bool cClassBDDA72DD::SetFlag21(bool flag)
{
	flag135 = flag;
	return true;
}

#pragma code_seg(".text$00949AF7")
bool cClassBDDA72DD::SetFlag40BC(bool flag)
{
	flag60 = flag;
	return true;
}

#pragma code_seg(".text$00949B03")
bool cClassBDDA72DD::SetValues40A4(int32_t a, int32_t b)
{
	valueD8 = a;
	valueDC = b;
	return true;
}

#pragma code_seg(".text$00949B1C")
bool cClassBDDA72DD::SetValue144(uint32_t value)
{
	value144 = value;
	return true;
}

#pragma code_seg(".text$00949B39")
uint32_t cClassBDDA72DD::GetValue144()
{
	return value144;
}

#pragma code_seg(".text$00949B40")
uint32_t cClassBDDA72DD::GetValue34()
{
	return value14C;
}

#pragma code_seg(".text$00949B47")
int32_t cClassBDDA72DD::GetFirstColumn()
{
	return 0;
}

#pragma code_seg(".text$00949B4A")
cIBDDA72DDCell *cClassBDDA72DD::GetCellPlayer(int32_t, int32_t, uint32_t)
{
	return 0;
}

#pragma code_seg(".text$00949B4F")
void cClassBDDA72DD::SetKey(const cGZPersistResourceKey &value)
{
	triple = value;
}

#pragma code_seg(".text$00949B6C")
const cGZPersistResourceKey &cClassBDDA72DD::GetKey()
{
	return triple;
}

#pragma code_seg(".text$00949B76")
void cClassBDDA72DD::SetFlag16C(bool flag)
{
	flag16C = flag;
}

#pragma code_seg(".text$00949E8D")
bool cClassBDDA72DD::SetPlayPercent(uint32_t value)
{
	value164 = value;
	UpdateCellPlayerMap();
	return true;
}

#pragma code_seg(".text$00949F6F")
bool cClassBDDA72DD::Reseed(uint32_t seed)
{
	for (ChildMap::iterator it = children.begin(); it != children.end(); ++it)
	{
		(*it).second->Reseed(seed);
		random.Seed(seed);
	}
	UpdateCellPlayerMap();
	return true;
}

#pragma code_seg(".text$00949FB9")
bool cClassBDDA72DD::SetXPos(uint32_t value)
{
	y = value;
	for (ChildMap::iterator it = children.begin(); it != children.end(); ++it)
		(*it).second->SetXPos(value);
	UpdateCellPlayerMap();
	return true;
}

#pragma code_seg(".text$00949FF9")
bool cClassBDDA72DD::SetYPos(uint32_t value)
{
	x = value;
	for (ChildMap::iterator it = children.begin(); it != children.end(); ++it)
		(*it).second->SetYPos(value);
	UpdateCellPlayerMap();
	return true;
}

#pragma code_seg(".text$0094A039")
bool cClassBDDA72DD::SetZoom(uint32_t value)
{
	value14C = value;
	for (ChildMap::iterator it = children.begin(); it != children.end(); ++it)
		(*it).second->SetZoom(value);
	UpdateCellPlayerMap();
	return true;
}

#pragma code_seg(".text$00948F62")
bool cClassBDDA72DD::CalculateCellplayer3DPosition(cIBDDA72DDCell *cell)
{
	uint32_t count = 0;
	for (uint32_t row = 0; row < mode58 + 1; row++)
		for (uint32_t col = 0; col < mode5C + 1; col++)
			if (gridFlags[row][col])
				count++;
	if (count == 0)
		return false;

	uint32_t newRow = lastRow;
	uint32_t newColumn = lastColumn;
	uint32_t pick = random.RandomUint32Uniform(count * 1000);
	bool found = false;
	for (uint32_t row = 0; row < mode58 + 1 && !found; row++)
	{
		for (uint32_t col = 0; col < mode5C + 1; col++)
		{
			if (gridFlags[row][col] && (row != lastRow || col != lastColumn))
			{
				if (pick < 1000)
				{
					newRow = row;
					newColumn = col;
					found = true;
					break;
				}
				pick -= 1000;
			}
		}
	}
	lastRow = newRow;
	lastColumn = newColumn;
	cell->SetFlag(flag60);
	cell->SetRange(valueD8, valueDC);
	cell->SetValues(gridA[newRow][newColumn], gridB[newRow][newColumn], gridC[newRow][newColumn]);
	return true;
}

#pragma code_seg(".text$00949348")
cIGZUnknown *cClassBDDA72DD::GetScore(uint32_t key)
{
	for (Child24Map::iterator it = map24.begin(), end = map24.end(); it != end; ++it)
	{
		if ((*it).first == key)
			return (*it).second;
	}
	return 0;
}

#pragma code_seg(".text$0094970D")
void cClassBDDA72DD::Tick(uint32_t)
{
	if (service && service->GetTestMode())
		return;

	for (CellList::iterator it = playing.begin(); it != playing.end(); ++it)
	{
		if (!(*it)->Check())
		{
			playing.erase(it);
			break;
		}
	}

	int32_t seconds = 7 - enabledChildren;
	if (seconds < 2)
		seconds = 2;
	if (volume != 0 && timer.GetElapsedTime() - lastTime > (uint32_t)(seconds * 1000))
	{
		if (playing.size() < 4)
		{
			uint32_t pick = random.RandomUint32Uniform(totalWeight);
			uint32_t sum = 0;
			for (CellMap::iterator it = cells.begin(); it != cells.end(); ++it)
			{
				cIBDDA72DDCell *cell = (*it).second;
				if (cell)
				{
					cIBDDA72DDInner *inner = cell->GetInner();
					if (inner)
					{
						sum += inner->GetWeight();
						if (sum >= pick)
						{
							playing.push_back(cell);
							cell->SetVolume(volume);
							CalculateCellplayer3DPosition(cell);
							cell->Start();
							break;
						}
					}
				}
			}
		}
		timer.Reset();
		timer.Restart();
		lastTime = 0;
	}

	for (CellList::iterator it = playing.begin(); it != playing.end(); ++it)
	{
		if (*it)
			(*it)->Update();
	}
}

#pragma code_seg(".text$00949C27")
bool cClassBDDA72DD::LoadScore(const cIGZString &path, uint32_t key)
{
	cRZAutoRefCountW3<cIDC1CF595> child;
	GZCOM()->GetClassObject(0x3C1CF59E, 0xDC1CF595, child.AsPPVoid());
	if (child)
	{
		if (child->LoadScore(path, 0))
		{
			children[key] = child;
			map24[key] = child->GetScore(0);
			SetScoreEnabled(key, false);
			child->SetVolume(volume);
			child->SetXPos(y);
			child->SetYPos(x);
			child->SetZoom(value14C);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$00949D19")
bool cClassBDDA72DD::UpdateCellPlayerMap()
{
	if (service && service->GetTestMode())
		return true;

	cells.clear();
	cellCount = 0;
	totalWeight = 0;
	enabledChildren = 0;
	for (ChildMap::iterator it = children.begin(); it != children.end(); ++it)
	{
		uint32_t key = (*it).first;
		if (key)
		{
			std::map<uint32_t, bool>::iterator flag = flags30.find(key);
			if (flag != flags30.end() && (*flag).second)
			{
				enabledChildren++;
				cIDC1CF595 *child = (*it).second;
				if (child)
				{
					child->GetScore(0);
					int32_t firstColumn = child->GetFirstColumn();
					int32_t lastColumn = child->GetLastColumn();
					int32_t firstRow = child->GetFirstRow();
					int32_t lastRow = child->GetLastRow();
					for (int32_t x = firstColumn; x <= lastColumn; x++)
					{
						for (int32_t y = firstRow; y <= lastRow; y++)
						{
							cIBDDA72DDCell *cell = child->GetCellPlayer(x, y, 0);
							if (cell)
							{
								cells[cellCount] = cell;
								cIBDDA72DDInner *inner = cell->GetInner();
								if (inner)
								{
									inners[cellCount] = inner;
									totalWeight += inner->GetWeight();
								}
								cellCount++;
							}
						}
					}
				}
			}
		}
	}
	return true;
}

#pragma code_seg(".text$00949EA4")
bool cClassBDDA72DD::SetScoreEnabled(uint32_t key, bool enabled)
{
	flags30[key] = enabled;
	if (!enabled)
	{
		ChildMap::iterator it = children.find(key);
		if (it != children.end())
		{
			cRZAutoRefCountW3<cIDC1CF595> child;
			child = (*it).second;
			if (child)
			{
				child->GetScore(0);
				int32_t firstColumn = child->GetFirstColumn();
				int32_t lastColumn = child->GetLastColumn();
				int32_t firstRow = child->GetFirstRow();
				int32_t lastRow = child->GetLastRow();
				for (int32_t x = firstColumn; x <= lastColumn; x++)
				{
					for (int32_t y = firstRow; y <= lastRow; y++)
					{
						cIBDDA72DDCell *cell = child->GetCellPlayer(x, y, 0);
						if (cell)
							cell->Stop();
					}
				}
			}
		}
	}
	UpdateCellPlayerMap();
	return true;
}
