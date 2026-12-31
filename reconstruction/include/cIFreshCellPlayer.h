#ifndef SC4_CIFRESHCELLPLAYER_H
#define SC4_CIFRESHCELLPLAYER_H

#include "gzcom.h"

struct cBDD9D7A5Data;

class __declspec(novtable) cIFreshCellPlayer : public cIGZUnknown
{
public:
	virtual cBDD9D7A5Data *GetCell() = 0;
	virtual bool SetCell(cBDD9D7A5Data *data) = 0;
	virtual bool Start() = 0;
	virtual void Update() = 0;
	virtual bool Stop() = 0;
	virtual bool Kill() = 0;
	virtual bool SetVol(int32_t volume) = 0;
	virtual bool IsPlaying() = 0;
	virtual bool IsBusy() = 0;
	virtual bool IsDead() = 0;
	virtual void SetDead(bool blocked) = 0;
	virtual void UpdatePosition() = 0;
	virtual bool SetHeadRelative(bool flag) = 0;
	virtual bool Set3DPosition(int32_t a, int32_t b, int32_t c) = 0;
	virtual bool SetMinMaxDistance(int32_t a, int32_t b) = 0;
	virtual void SetExternalSoundSystemInterface(cIGZUnknown *object) = 0;
	virtual bool GetHeadRelative() = 0;
	virtual int32_t GetValueA() = 0;
	virtual int32_t GetValueB() = 0;
	virtual int32_t GetValueC() = 0;
};

#endif
