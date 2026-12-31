#ifndef SC4_CFRESHCELLPLAYER_H
#define SC4_CFRESHCELLPLAYER_H

#include "cBDD9D7A5Base.h"
#include "cIFreshCellPlayer.h"
#include "cIBDD9D7A5Sound.h"
#include "cIBDD9D7A5Voice.h"
#include "cRZAutoRefCount.h"

struct cBDD9D7A5Data;
struct cBDD9D7A5Owner;

class cFreshCellPlayer : public cIFreshCellPlayer, public cBDD9D7A5Base
{
public:
	cFreshCellPlayer();
	cFreshCellPlayer(cBDD9D7A5Owner *owner);

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cBDD9D7A5Data *GetCell();
	virtual bool SetCell(cBDD9D7A5Data *data);
	virtual bool Start();
	virtual void Update();
	virtual bool Stop();
	virtual bool Kill();
	virtual bool SetVol(int32_t volume);
	virtual bool IsPlaying();
	virtual bool IsBusy();
	virtual bool IsDead();
	virtual void SetDead(bool blocked);
	virtual void UpdatePosition();
	virtual bool SetHeadRelative(bool flag);
	virtual bool Set3DPosition(int32_t a, int32_t b, int32_t c);
	virtual bool SetMinMaxDistance(int32_t a, int32_t b);
	virtual void SetExternalSoundSystemInterface(cIGZUnknown *object);
	virtual bool GetHeadRelative();
	virtual int32_t GetValueA();
	virtual int32_t GetValueB();
	virtual int32_t GetValueC();

protected:
	void UpdateVolume();                    // 0x00945820
	bool OnSoundState(cBDD9D7A5Data *data); // 0x00945C20

	uint32_t refCount;                      // +0x14
	cBDD9D7A5Owner *owner;                  // +0x18
	cRZAutoRefCount<cIBDD9D7A5Voice> voice; // +0x1C
	int32_t state;                          // +0x20
	cBDD9D7A5Data *data;                    // +0x24
	int32_t repeatsLeft;                    // +0x28
	bool flag2C;                            // +0x2C
	bool flag2D;                            // +0x2D
	uint8_t pad2E[2];
	int32_t fadeVolume;                     // +0x30
	int32_t volume;                         // +0x34
	int32_t effectiveVolume;                // +0x38
	bool hasValues;                         // +0x3C
	bool flag3D;                            // +0x3D
	uint8_t pad3E[2];
	int32_t valueA;                         // +0x40
	int32_t valueB;                         // +0x44
	int32_t valueC;                         // +0x48
	int32_t rangeA;                         // +0x4C
	int32_t rangeB;                         // +0x50
	cRZAutoRefCount<cIBDD9D7A5Sound> sound; // +0x54
	bool blocked;                           // +0x58
};

#endif
