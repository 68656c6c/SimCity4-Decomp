#ifndef SC4_CIDC1CF595_H
#define SC4_CIDC1CF595_H

#include "gzcom.h"

class cIBDDA72DDCell;
struct cGZPersistResourceKey;
class cIGZString;

class cIDC1CF595 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Init(const cGZPersistResourceKey &key) = 0;
	virtual bool LoadScore(const cIGZString &path, uint32_t key) = 0;
	virtual cIGZUnknown *GetScore(uint32_t key) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Play() = 0;
	virtual bool IsStarted() = 0;
	virtual bool Stop() = 0;
	virtual bool SetVolume(uint32_t volume) = 0;
	virtual bool FadeVolume(uint32_t time, int32_t volume, bool stopAfter) = 0;
	virtual bool SetYPos(uint32_t y) = 0;
	virtual bool SetXPos(uint32_t x) = 0;
	virtual bool SetZoom(uint32_t value) = 0;
	virtual bool SetPlayPercent(uint32_t value) = 0;
	virtual bool SetTempo(uint32_t value) = 0;
	virtual uint32_t GetX() = 0;
	virtual uint32_t GetY() = 0;
	virtual uint32_t GetValue34() = 0;
	virtual bool SetFlag21(bool flag) = 0;
	virtual int32_t GetFirstColumn() = 0;
	virtual int32_t GetLastColumn() = 0;
	virtual int32_t GetFirstRow() = 0;
	virtual int32_t GetLastRow() = 0;
	virtual cIBDDA72DDCell *GetCellPlayer(int32_t x, int32_t y, uint32_t) = 0;
	virtual bool Reseed(uint32_t seed) = 0;
	virtual bool SetFlag40BC(bool flag) = 0;
	virtual bool SetValues40A4(int32_t a, int32_t b) = 0;
	virtual bool SetMode40B4(uint32_t mode) = 0;
	virtual bool SetMode40B8(uint32_t mode) = 0;
	virtual bool SetGridFlag(uint32_t row, uint32_t col, bool flag) = 0;
	virtual bool SetDivision3DPosition(uint32_t row, uint32_t col, int32_t a, int32_t b, int32_t c) = 0;
	virtual void SetKey(const cGZPersistResourceKey &value) = 0;
	virtual const cGZPersistResourceKey &GetKey() = 0;
	virtual void SetObject4140(cIGZUnknown *object) = 0;
};

#endif
