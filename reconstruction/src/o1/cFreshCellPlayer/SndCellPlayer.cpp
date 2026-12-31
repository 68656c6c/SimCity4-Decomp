// flags: o1
// cFreshCellPlayer (name not known; class ID 0xBDD9D7A5, interface 0x5DD9D787,
// vtable 0x00AD48A0, 0x5C bytes): one cell of a cClass3C1CF59E grid (see
// w3_3c1cf59e.cpp). It plays the cell data (cClass7DD9C9F2) it is given
// through a sound object at +0x1C, with a volume, a 3-value position, a
// range and a state (+0x20: 0 idle, 2 started, 3 playing). Its second base
// (+4, vtable 0x00AD487C, constructor 0x0097996D) holds the virtual
// destructor. Several accessors are shared with other classes (identical
// code folding) and are defined there. Names are inferred.
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cFreshCellPlayer.h"

class cClass3C1CF59E;
class cClass7DD9C9F2;

// (only the parts of the owner and the cell data used here)
struct cBDD9D7A5Owner
{
	uint8_t pad00[0x10];
	struct cRandomHolder *random;   // +0x10 (a cRZRandom *)
	int32_t volume;                 // +0x14
	uint8_t pad18[4];
	struct cOwnerData *data;        // +0x1C
};

struct cOwnerData
{
	uint8_t pad00[8];
	int32_t volume;                 // +0x08
};

struct cBDD9D7A5Data
{
	uint8_t pad00[0x24];
	int32_t volume;                 // +0x24
	int32_t x;                      // +0x28
	int32_t y;                      // +0x2C
	bool flag30;                    // +0x30
	bool random;                    // +0x31
	uint8_t pad32[6];
	int32_t loops;                  // +0x38
	uint8_t pad3C[0x0C];
	int32_t repeat;                 // +0x48
	uint8_t pad4C[4];
	bool once;                      // +0x50
};

#pragma code_seg(".text$009458D6")
cFreshCellPlayer::cFreshCellPlayer(cBDD9D7A5Owner *newOwner)
	: refCount(0), owner(newOwner), state(0), data(0),
	  flag2C(false), flag2D(false), hasValues(false), valueA(0), valueB(0),
	  volume(0x400), flag3D(true), valueC(100), rangeA(1000), rangeB(100), blocked(false)
{
}

#pragma code_seg(".text$00945C6C")
cFreshCellPlayer::cFreshCellPlayer()
	: refCount(0), owner(0), state(0), data(0),
	  flag2C(false), flag2D(false), hasValues(false), valueA(0), valueB(0),
	  volume(0x400), flag3D(true), valueC(100), rangeA(1000), rangeB(100), blocked(false)
{
}

#pragma code_seg(".text$009457FB")
bool cFreshCellPlayer::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 1)
		*outPtr = this;
	else if (iid == 0x5DD9D787)
		*outPtr = this;
	else
		return false;
	AddRef();
	return true;
}

// (AddRef, 0x00945942 "return ++refCount;", is code the original shares with
// other classes; another source defines it, so it is only declared here)

#pragma code_seg(".text$009457E1")
uint32_t cFreshCellPlayer::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$00945820")
void cFreshCellPlayer::UpdateVolume()
{
	effectiveVolume = data->volume * fadeVolume;
	effectiveVolume = owner->volume * effectiveVolume / 0x100000;
	effectiveVolume = owner->data->volume * volume * effectiveVolume / 0x100000;
}

#pragma code_seg(".text$00945949")
bool cFreshCellPlayer::IsPlaying()
{
	return state == 2;
}

#pragma code_seg(".text$00945953")
bool cFreshCellPlayer::IsBusy()
{
	return state != 0;
}

#pragma code_seg(".text$0094595C")
bool cFreshCellPlayer::IsDead()
{
	return blocked;
}

#pragma code_seg(".text$00945960")
void cFreshCellPlayer::SetDead(bool newBlocked)
{
	blocked = newBlocked;
}

#pragma code_seg(".text$0094596A")
bool cFreshCellPlayer::SetHeadRelative(bool flag)
{
	flag3D = flag;
	return true;
}

#pragma code_seg(".text$00945976")
bool cFreshCellPlayer::Set3DPosition(int32_t a, int32_t b, int32_t c)
{
	valueA = a;
	valueB = b;
	valueC = c;
	hasValues = true;
	return true;
}

#pragma code_seg(".text$00945994")
bool cFreshCellPlayer::SetMinMaxDistance(int32_t a, int32_t b)
{
	rangeA = a;
	rangeB = b;
	return true;
}

#pragma code_seg(".text$00945A70")
bool cFreshCellPlayer::Kill()
{
	voice = 0;
	state = 0;
	flag2D = false;
	return true;
}

#pragma code_seg(".text$00945A89")
bool cFreshCellPlayer::SetVol(int32_t newVolume)
{
	volume = newVolume;
	if (!voice)
		return true;
	UpdateVolume();
	return voice->SetVolume(effectiveVolume);
}

#pragma code_seg(".text$00945C20")
bool cFreshCellPlayer::OnSoundState(cBDD9D7A5Data *soundData)
{
	if (state == 2)
		sound->Play(soundData, (float)soundData->loops);
	switch (state)
	{
	case 2:
		if (soundData->loops)
			state = 3;
		return true;
	case 3:
		return true;
	default:
		state = 0;
		return true;
	}
}

#pragma code_seg(".text$00945C64")
void cFreshCellPlayer::SetExternalSoundSystemInterface(cIGZUnknown *object)
{
	sound = (cIBDD9D7A5Sound *)object;
}
