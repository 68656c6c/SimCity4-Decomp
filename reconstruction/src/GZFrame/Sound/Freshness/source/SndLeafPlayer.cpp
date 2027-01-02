// flags: o1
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
#include "cRZString.h"
#include "cRZCriticalSection.h"
#include "cRZTimer.h"
#include "cRZRandom.h"
#include "cIGZDBSerialRecordAsIGZFile.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResourceManager.h"
#include "cI5B34F0AF.h"
#include "cFreshScore.h"
#include "cBDDA72DDPos.h"
#include "cIBDDA72DDCell.h"
#include "cBDDA72DDCellSide.h"
#include "cBDDA72DDCellObj.h"
#include "cGZPersistResourceKey.h"
#include "cISndService.h"
#include "cIDC1CF595.h"
#include "cFreshPlayer.h"

#pragma intrinsic(memset)

class cIDC1CF595;

cISndService *GetService913C9E();  // 0x00913C9E (the cached 0x23CECBA0 service)

class cFreshPlayer;

extern int32_t gBDDA72DDChanceTable[21];   // 0x00B16F30

// the data record (constructor 0x0094585F, 0x4048 bytes)
class cIGZFile;

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Close() = 0;
};

class cGZDBSerialRecordAsIGZFile : public cIGZDBSerialRecordAsIGZFile, public cIGZFile
{
public:
	cGZDBSerialRecordAsIGZFile(cIGZPersistDBSerialRecord *record);   // 0x0096EC7C
	~cGZDBSerialRecordAsIGZFile();                                    // 0x0096E93A
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool SetDBSerialRecord(cIGZPersistDBSerialRecord *record);
	virtual cIGZPersistDBSerialRecord *GetDBSerialRecord();
	virtual cIGZFile *AsIGZFile();
	virtual bool Close();                                             // 0x0096DCBC
protected:
	uint32_t refCount;
	cIGZPersistDBSerialRecord *record;
};

// the resource manager service pointer (constructor 0x004496C0, destructor 0x004495C0)
class cResManPtrW3
{
public:
	cResManPtrW3();
	~cResManPtrW3();
	cIGZPersistResourceManager *operator->() const { return p; }
	operator cIGZPersistResourceManager *() const { return p; }
private:
	cIGZPersistResourceManager *p;
};

#pragma code_seg(".text$009489AE")
cFreshPlayer::cFreshPlayer()
	: loaded(false), refCount(0), random(0), volume(0x400), timer(0), data(0),
	  started(false), flag21(false), value24(0), y(1), x(1), value30(1), value34(1),
	  cellCount(0xF), value3C(0), value40(1), value44(0), value48(0), value4C(4),
	  radiusY(3), radiusX(3), value5C(0), value60(0), value64(0), value68(0),
	  value6C(1), value70(1),
	  value4088(100), value408C(0), flag4090(false), fading(false), fader(0),
	  fadeStep(100), fadeTarget(0), value40A4(100), value40A8(1000), lastRow(0), lastColumn(0),
	  mode40B4(2), mode40B8(2), flag40BC(true)
{
	random = new cRZRandom(-1);
	random->Seed(-1);
	for (int32_t i = 0; i < 64; i++)
		for (int32_t j = 0; j < 64; j++)
			cells[i][j] = 0;
	memset(gridFlags, 0, sizeof(gridFlags));
	gridFlags[1][0] = true;
	gridFlags[0][1] = true;
	gridFlags[2][1] = true;
	gridFlags[1][2] = true;
	for (uint32_t row = 0; row < mode40B4 + 1; row++)
	{
		for (uint32_t col = 0; col < mode40B8 + 1; col++)
		{
			gridA[row][col] = value40A4 * (row - 1);
			gridB[row][col] = 0;
			gridC[row][col] = value40A4 * (1 - col);
		}
	}
}

#pragma code_seg(".text$00948C54")
cFreshPlayer::~cFreshPlayer()
{
	if (random)
	{
		delete random;
		random = 0;
	}
	Shutdown();
}

#pragma code_seg(".text$00946FE6")
bool cFreshPlayer::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xDC1CF595)
		return false;
	*outPtr = static_cast<cIDC1CF595 *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$00947004")
uint32_t cFreshPlayer::Release()
{
	if (refCount == 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$0094701E")
bool cFreshPlayer::Init()
{
	cRZCriticalSectionHolder lock(sLock);
	if (loaded)
		return true;

	value5C = -1;
	value60 = -1;
	value64 = -1;
	value68 = -1;
	volume = data->volume;
	y = 1;
	x = 1;
	value30 = 1;
	value48 = data->value10;
	value4C = data->value14;
	radiusY = data->radiusY;
	radiusX = data->radiusX;
	for (int32_t i = 0; i < data->width; i++)
	{
		for (int32_t j = 0; j < data->height; j++)
		{
			cBDDA72DDCellData *cellData = data->GetCellData(i, j, 0);
			if (cellData)
			{
				cBDDA72DDCellObj *cell = new cBDDA72DDCellObj(this);
				cell->SetData(cellData);
				cells[i][j] = cell;
			}
		}
	}
	cellCount = 0;
	for (int32_t i = 0; i < data->width; i++)
	{
		for (int32_t j = 0; j < data->height; j++)
		{
			if (IsInRange(i, j))
				cellCount++;
		}
	}
	loaded = true;
	return true;
}

#pragma code_seg(".text$00947150")
bool cFreshPlayer::StartWithVolume(uint32_t newVolume)
{
	SetVolume(newVolume);
	return Play();
}

#pragma code_seg(".text$00947167")
bool cFreshPlayer::Stop()
{
	cRZCriticalSectionHolder lock(sLock);
	return StopNoLock();
}

#pragma code_seg(".text$00947197")
void cFreshPlayer::StopFade()
{
	if (fading)
	{
		fader->Stop();
		sLock.Lock();
		fading = false;
		sLock.Unlock();
		fader->Stop();
		delete fader;
		fader = 0;
	}
}

#pragma code_seg(".text$009471EE")
bool cFreshPlayer::IsInRange(int32_t cellX, int32_t cellY)
{
	bool result;
	if (abs(cellX - x) > radiusX)
		result = false;
	else
		result = abs(cellY - y) <= radiusY;
	return result;
}

#pragma code_seg(".text$00947519")
void cFreshPlayer::StopCell(int32_t cellX, int32_t cellY)
{
	value5C = cellX;
	value60 = cellY;
	cBDDA72DDCellObj *cell = cells[cellX][cellY];
	if (!cell->IsPlaying())
		cell->Check();
	if (cell->IsPlaying())
		cell->Stop();
}

#pragma code_seg(".text$00947559")
bool cFreshPlayer::SetVolume(uint32_t newVolume)
{
	cRZCriticalSectionHolder lock(sLock);
	return SetVolumeUnlocked(newVolume);
}

#pragma code_seg(".text$0094758E")
bool cFreshPlayer::SetVolumeUnlocked(uint32_t newVolume)
{
	if (loaded)
	{
		volume = newVolume;
		for (int32_t i = 0; i < data->width; i++)
		{
			for (int32_t j = 0; j < data->height; j++)
			{
				cBDDA72DDCellObj *cell = cells[i][j];
				if (cell)
					cell->SetVolume(volume);
			}
		}
	}
	return true;
}

#pragma code_seg(".text$009475FB")
int32_t cFreshPlayer::FadeTime(int32_t value)
{
	if (value24 == 0)
		return -1;
	return (value - value44) * 60000 / (int32_t)value24;
}

#pragma code_seg(".text$0094761C")
void cFreshPlayer::FadeStep()
{
	if (sLock.IsLocked())
		return;
	cRZCriticalSectionHolder lock(sLock);
	if (fading)
	{
		int32_t newVolume = volume + fadeStep;
		if (newVolume < 0)
			newVolume = 0;
		if (newVolume > 0x400)
			newVolume = 0x400;
		SetVolumeUnlocked(newVolume);
		if (fadeStep < 0 && newVolume <= fadeTarget)
		{
			StopFade();
			if (stopAfterFade)
				StopNoLock();
		}
		else if (fadeStep > 0 && newVolume >= fadeTarget)
			StopFade();
	}
}

#pragma code_seg(".text$009476C3")
void cFreshPlayer::UpdatePlayerInfo()
{
	cellCount = 0;
	typeCount = 0;
	bool seen[32] = { false };
	for (int32_t i = GetFirstColumn(); i <= GetLastColumn(); i++)
	{
		for (int32_t j = GetFirstRow(); j <= GetLastRow(); j++)
		{
			cBDDA72DDCellData *cellData = data->cells[i][j];
			if (cellData)
			{
				if (cellData->type)
				{
					if (!seen[cellData->type])
					{
						seen[cellData->type] = true;
						typeCount++;
					}
				}
				else
					typeCount++;
				cellCount++;
			}
		}
	}
}

#pragma code_seg(".text$0094776D")
bool cFreshPlayer::SetZoom(uint32_t value)
{
	if (loaded)
		value34 = value;
	return true;
}

#pragma code_seg(".text$0094777F")
bool cFreshPlayer::SetPlayPercent(uint32_t value)
{
	if (loaded)
		value4088 = value;
	return true;
}

#pragma code_seg(".text$00947794")
bool cFreshPlayer::SetFlag21(bool flag)
{
	if (loaded)
		flag21 = flag;
	return true;
}

#pragma code_seg(".text$009477A6")
int32_t cFreshPlayer::CountPlaying()
{
	int32_t count = 0;
	for (int32_t i = 0; i < data->width; i++)
	{
		for (int32_t j = 0; j < data->height; j++)
		{
			if (cells[i][j] && cells[i][j]->IsPlaying())
				count++;
		}
	}
	return count;
}

#pragma code_seg(".text$0094780D")
int32_t cFreshPlayer::CountFlagged()
{
	int32_t count = 0;
	for (int32_t i = 0; i < data->width; i++)
	{
		for (int32_t j = 0; j < data->height; j++)
		{
			if (cells[i][j] && cells[i][j]->flag2D)
				count++;
		}
	}
	return count;
}

#pragma code_seg(".text$00947858")
int32_t cFreshPlayer::CountChecked()
{
	int32_t count = 0;
	for (int32_t i = 0; i < data->width; i++)
	{
		for (int32_t j = 0; j < data->height; j++)
		{
			if (cells[i][j] && cells[i][j]->Check())
				count++;
		}
	}
	return count;
}

#pragma code_seg(".text$009478BF")
bool cFreshPlayer::Recount()
{
	if (loaded)
	{
		if (!started)
			return false;
		CountPlaying();
		CountChecked();
	}
	return true;
}

#pragma code_seg(".text$009478EA")
bool cFreshPlayer::SetRadius(uint32_t newX, uint32_t newY)
{
	radiusX = newX;
	radiusY = newY;
	return true;
}

#pragma code_seg(".text$009478FD")
bool cFreshPlayer::GetRadius(uint32_t &outX, uint32_t &outY)
{
	outX = radiusX;
	outY = radiusY;
	return true;
}

#pragma code_seg(".text$00947914")
void cFreshPlayer::SetValues6C(uint32_t a, uint32_t b)
{
	value6C = a;
	value70 = b;
}

#pragma code_seg(".text$00947925")
int32_t cFreshPlayer::Unknown63()
{
	int32_t result = value4088 * data->value10 / 100;
	int32_t height = data->height - 1;
	if (height == 0)
		height = 1;
	int32_t partY = (y + 1) * data->value18 / height;
	int32_t width = data->width - 1;
	if (width == 0)
		width = 1;
	result += (x + 1) * data->value1C / width + partY;
	if (result > typeCount)
		result = typeCount;
	return result;
}

#pragma code_seg(".text$00947982")
int32_t cFreshPlayer::Unknown64()
{
	return data->value14 * value4088 / 100;
}

#pragma code_seg(".text$00947996")
int32_t cFreshPlayer::GetFirstColumn()
{
	int32_t first = x - radiusX;
	if (first < 0)
		first = 0;
	return first;
}

#pragma code_seg(".text$009479A1")
int32_t cFreshPlayer::GetLastColumn()
{
	int32_t last = radiusX + x;
	if (last >= data->width)
		last = data->width - 1;
	return last;
}

#pragma code_seg(".text$009479B5")
int32_t cFreshPlayer::GetFirstRow()
{
	int32_t first = y - radiusY;
	if (first < 0)
		first = 0;
	return first;
}

#pragma code_seg(".text$009479C0")
int32_t cFreshPlayer::GetLastRow()
{
	int32_t last = radiusY + y;
	if (last >= data->height)
		last = data->height - 1;
	return last;
}

#pragma code_seg(".text$009479D4")
bool cFreshPlayer::Reseed(uint32_t seed)
{
	random->Seed(seed);
	value3C = 0;
	value40 = 1;
	value44 = 0;
	value48 = 0;
	value4C = 4;
	value5C = 0;
	value60 = 0;
	value64 = 0;
	value68 = 0;
	UpdatePlayerInfo();
	if (started)
	{
		Stop();
		Play();
	}
	return true;
}

#pragma code_seg(".text$00947A2A")
bool cFreshPlayer::SetGridFlag(uint32_t row, uint32_t col, bool flag)
{
	if (row < 3 && col < 3)
	{
		gridFlags[row][col] = flag;
		return true;
	}
	return false;
}

#pragma code_seg(".text$00947A55")
bool cFreshPlayer::SetDivision3DPosition(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c)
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

#pragma code_seg(".text$00947AA9")
bool cFreshPlayer::SetMode40B4(uint32_t mode)
{
	if (mode >= 3)
		return false;
	mode40B4 = mode;
	return true;
}

#pragma code_seg(".text$00947AC1")
bool cFreshPlayer::SetMode40B8(uint32_t mode)
{
	if (mode >= 3)
		return false;
	mode40B8 = mode;
	return true;
}

#pragma code_seg(".text$00947D28")
bool cFreshPlayer::Shutdown()
{
	StopFade();
	cRZCriticalSectionHolder lock(sLock);
	if (loaded)
	{
		Stop();
		if (data)
		{
			delete data;
			data = 0;
		}
		for (int32_t i = 0; i < 64; i++)
		{
			for (int32_t j = 0; j < 64; j++)
			{
				if (cells[i][j])
				{
					delete cells[i][j];
					cells[i][j] = 0;
				}
			}
		}
	}
	started = false;
	loaded = false;
	object4140 = 0;
	return true;
}

#pragma code_seg(".text$00947DB8")
bool cFreshPlayer::Play()
{
	cRZCriticalSectionHolder lock(sLock);
	if (loaded)
	{
		if (fading)
			StopFade();
		if (!started)
		{
			flag21 = false;
			value24 = data->value30;
			value44 = data->value34;
			if (data->value34 > 2)
				value44 = data->value34 - 1;
			value3C = value44;
			value40 = value44;
			UpdatePlayerInfo();
			timer = new cRZTimer(4);
			timer->Start();
			SetXPos(data->x);
			SetYPos(data->y);
			started = true;
			if (GetService913C9E())
				GetService913C9E()->RegisterTarget(static_cast<cI5B34F0AF *>(this), 0xFA);
		}
	}
	return true;
}

#pragma code_seg(".text$00947E90")
bool cFreshPlayer::StopNoLock()
{
	if (loaded && started)
	{
		if (GetService913C9E())
			GetService913C9E()->UnregisterTarget(static_cast<cI5B34F0AF *>(this));
		StopFade();
		if (timer)
		{
			timer->Stop();
			delete timer;
			timer = 0;
		}
		for (int32_t i = 0; i < data->width; i++)
		{
			for (int32_t j = 0; j < data->height; j++)
			{
				if (cells[i][j] && cells[i][j]->IsPlaying())
					cells[i][j]->Stop();
			}
		}
		started = false;
	}
	return true;
}

#pragma code_seg(".text$009482C5")
bool cFreshPlayer::ToggleCell(int32_t cellX, int32_t cellY)
{
	if (cells[cellX][cellY]->IsPlaying())
		StopCell(cellX, cellY);
	else
	{
		cBDDA72DDCellObj *cell = cells[cellX][cellY];
		if (CalculateCellplayer3DPosition(cell))
		{
			cell->SetData(data->cells[cellX][cellY]);
			cell->Start();
		}
	}
	return true;
}

#pragma code_seg(".text$00948321")
void cFreshPlayer::FadeCallback(void *owner)
{
	static_cast<cFreshPlayer *>(owner)->FadeStep();
}

#pragma code_seg(".text$0094832A")
bool cFreshPlayer::FadeVolume(uint32_t time, int32_t newVolume, bool stopAfter)
{
	cRZCriticalSectionHolder lock(sLock);
	cRZTimer unused(4);
	bool ok = loaded && started;
	if (!ok)
		return true;
	int32_t step = (newVolume - (int32_t)volume) / 20;
	stopAfterFade = stopAfter;
	fadeTarget = newVolume;
	fadeStep = step;
	if (step == 0)
	{
		SetVolume(newVolume);
		if (stopAfter)
			Stop();
	}
	else if (!fading)
	{
		fader = new cRZCallbackTimer;
		fader->SetCallback2(FadeCallback, this);
		fader->SetResolution(100);
		fader->StartPeriodic((int32_t)time / 20, 0);
		fading = true;
	}
	return true;
}

#pragma code_seg(".text$00948420")
bool cFreshPlayer::SetTempo(uint32_t value)
{
	cRZCriticalSectionHolder lock(sLock);
	bool ok = IsStarted() && value24 != value;
	if (!ok)
		return true;
	value24 = value;
	timer->Stop();
	timer->Restart();
	value40 = value44 + value3C;
	timer->GetElapsedTime();
	int32_t v = value40;
	FadeTime(v);
	FadeTime(v);
	timer->GetElapsedTime();
	return true;
}

#pragma code_seg(".text$009484A0")
bool cFreshPlayer::SetXPos(uint32_t value)
{
	if (loaded)
	{
		int32_t height = data->height;
		int32_t pos = height * (int32_t)value / 1000;
		if (data->snap)
			pos = pos / (2 * radiusY + 1) * (2 * radiusY + 1) + radiusY;
		if (pos >= height - radiusY)
			pos = height - radiusY - 1;
		if (pos < radiusY)
			pos = radiusY;
		if (pos < 0)
			pos = 0;
		if (pos >= height)
			pos = height - 1;
		y = pos;
		UpdatePlayerInfo();
	}
	return true;
}

#pragma code_seg(".text$00948504")
bool cFreshPlayer::SetYPos(uint32_t value)
{
	if (loaded)
	{
		int32_t width = data->width;
		int32_t pos = width * (int32_t)value / 1000;
		if (data->snap)
			pos = pos / (2 * radiusX + 1) * (2 * radiusX + 1) + radiusX;
		if (pos >= width - radiusX)
			pos = width - radiusX - 1;
		if (pos < radiusX)
			pos = radiusX;
		if (pos > width - 1)
			pos = width - 1;
		if (pos < 0)
			pos = 0;
		x = pos;
		UpdatePlayerInfo();
	}
	return true;
}

#pragma code_seg(".text$00948568")
void cFreshPlayer::SetObject4140(cIGZUnknown *object)
{
	object4140 = object;
}

#pragma code_seg(".text$00948B7F")
cFreshScore *cFreshPlayer::GetScore(uint32_t)
{
	return data;
}

#pragma code_seg(".text$00948B85")
bool cFreshPlayer::IsStarted()
{
	return started;
}

#pragma code_seg(".text$00948B89")
cBDDA72DDCellObj *cFreshPlayer::GetCellPlayer(int32_t cellX, int32_t cellY, uint32_t)
{
	return cells[cellX][cellY];
}

#pragma code_seg(".text$00948B9B")
bool cFreshPlayer::SetFlag40BC(bool flag)
{
	flag40BC = flag;
	return true;
}

#pragma code_seg(".text$00948BAA")
bool cFreshPlayer::SetValues40A4(int32_t a, int32_t b)
{
	value40A4 = a;
	value40A8 = b;
	return true;
}

#pragma code_seg(".text$00948BC3")
void cFreshPlayer::SetValue408C(uint32_t value)
{
	value408C = value;
}

#pragma code_seg(".text$00948BD0")
void cFreshPlayer::SetFlag4090(bool flag)
{
	flag4090 = flag;
}

#pragma code_seg(".text$00948BDD")
void cFreshPlayer::SetKey(const cGZPersistResourceKey &value)
{
	triple = value;
}

#pragma code_seg(".text$00948BFA")
const cGZPersistResourceKey &cFreshPlayer::GetKey()
{
	return triple;
}

#pragma code_seg(".text$00948C11")
bool cFreshPlayer::LoadScore(const cIGZString &path, uint32_t)
{
	cRZString copy(path);
	return LoadPath(copy);
}

#pragma code_seg(".text$00948E0B")
bool cFreshPlayer::Init(cFreshScore *newData, const cRZString &newName)
{
	cRZCriticalSectionHolder lock(sLock);
	data = newData;
	name = newName;
	return Init();
}

#pragma code_seg(".text$00948E4E")
bool cFreshPlayer::GetName(cRZString &out)
{
	out = name;
	return true;
}

#pragma code_seg(".text$00947AD9")
bool cFreshPlayer::CalculateCellplayer3DPosition(cBDDA72DDCellObj *cell)
{
	uint32_t count = 0;
	for (uint32_t row = 0; row < mode40B4 + 1; row++)
		for (uint32_t col = 0; col < mode40B8 + 1; col++)
			if (gridFlags[row][col])
				count++;
	if (count == 0)
		return false;

	uint32_t newRow = lastRow;
	uint32_t newColumn = lastColumn;
	uint32_t pick = random->RandomUint32Uniform(count * 1000);
	bool found = false;
	for (uint32_t row = 0; row < mode40B4 + 1 && !found; row++)
	{
		for (uint32_t col = 0; col < mode40B8 + 1; col++)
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
	cell->SetFlag(flag40BC);
	cell->SetRange(value40A4, value40A8);
	cell->SetValues(gridA[newRow][newColumn], gridB[newRow][newColumn], gridC[newRow][newColumn]);
	return true;
}

#pragma code_seg(".text$00948573")
int32_t cFreshPlayer::RateCell(int32_t cellX, int32_t cellY, int32_t type)
{
	cBDDA72DDCellData *cellData = data->cells[cellX][cellY];
	cBDDA72DDCellObj *cell = cells[cellX][cellY];
	if (!cellData || cell->IsBlocked() || cell->IsPlaying() || !IsInRange(cellX, cellY))
		return 0;
	if (cellX == value5C && cellY == value60)
		return 0;
	if (cellData->type)
	{
		for (int32_t i = 0; i < data->width; i++)
		{
			for (int32_t j = 0; j < data->height; j++)
			{
				if (cells[i][j] && cells[i][j]->cellData && cellData->type == cells[i][j]->cellData->type)
				{
					if (cells[i][j]->IsPlaying() && !cells[i][j]->flag2D)
						return 0;
				}
			}
		}
	}
	for (std::list<cBDDA72DDPos>::iterator it = cellData->linked.begin(); it != cellData->linked.end(); ++it)
	{
		int32_t px = (*it).x;
		int32_t py = (*it).y;
		if (px < data->width && py < data->height)
		{
			cBDDA72DDCellObj *other = cells[px][py];
			if (other->IsPlaying() && !other->flag2D)
				return 0;
		}
	}
	if (cellData->chance > 20)
		cellData->chance = 20;
	if (cellData->chance < 0)
		cellData->chance = 0;
	if (cellData->chance == 0)
		return 0;
	if (cellData->chance == 20)
	{
		if (type && cellData->type == type)
			return 101;
		return 100;
	}
	if (cellCount == 0)
		cellCount = 10;
	if (type && cellData->type == type)
		return 2;
	int32_t limit = gBDDA72DDChanceTable[cellData->chance] / cellCount;
	return rand() < limit;
}

#pragma code_seg(".text$00947C38")
bool cFreshPlayer::Init(const cGZPersistResourceKey &key)
{
	bool result = false;
	SetKey(key);
	cResManPtrW3 resMan;
	if (resMan)
	{
		cIGZPersistDBSegment *segment;
		if (resMan->FindDBSegment(key, &segment))
		{
			cIGZPersistDBRecord *record = 0;
			if (segment->OpenRecord(key, &record, 1))
			{
				cIGZPersistDBSerialRecord *serialRecord = 0;
				if (record->QueryInterface(0xC56B8F08, (void **)&serialRecord))
				{
					cGZDBSerialRecordAsIGZFile file(serialRecord);
					data = new cFreshScore;
					result = data->LoadScore(file);
					file.Close();
					serialRecord->Release();
				}
				record->Release();
			}
			segment->Release();
			if (result)
				return Init();
		}
	}
	return false;
}

