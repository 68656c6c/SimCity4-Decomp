// flags: o1
// cFreshCellPlayer_00945D1A (name not known; class ID 0xBDD9D7A5, interface 0x5DD9D787,
// vtable 0x00AD48A0, 0x5C bytes): one cell of a cClass3C1CF59E_00945D1A grid (see
// w3_3c1cf59e.cpp). It plays the cell data (cClass7DD9C9F2_00945D1A) it is given
// through a sound object at +0x1C, with a volume, a 3-value position, a
// range and a state (+0x20: 0 idle, 2 started, 3 playing). Its second base
// (+4, vtable 0x00AD487C, constructor 0x0097996D) holds the virtual
// destructor. Several accessors are shared with other classes (identical
// code folding) and are defined there. Names are inferred.
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cRZRandom.h"
#include "cBDD9D7A5Base.h"
#include "cIFreshCellPlayer.h"
#include "cIBDD9D7A5Sound.h"
#include "cIBDD9D7A5Voice.h"

// (only the parts of the owner and the cell data used here)

struct cBDD9D7A5Owner_00945D1A
{
	uint8_t pad00[0x10];
	cRZRandom *random;   // +0x10
	int32_t volume;                 // +0x14
	uint8_t pad18[4];
	struct cOwnerData_00945D1A *data;        // +0x1C
};

struct cOwnerData_00945D1A
{
	uint8_t pad00[8];
	int32_t volume;                 // +0x08
};

struct cBDD9D7A5Data_00945D1A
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

// a service whose slot +0x7C removes a target (constructor 0x004302E0, destructor 0x00430310)
class cIServiceRT_00945D1A : public cIGZUnknown
{
public:
	virtual void U03() = 0;
	virtual void U04() = 0;
	virtual void U05() = 0;
	virtual void U06() = 0;
	virtual void U07() = 0;
	virtual void U08() = 0;
	virtual void U09() = 0;
	virtual void U10() = 0;
	virtual void U11() = 0;
	virtual void U12() = 0;
	virtual void U13() = 0;
	virtual void U14() = 0;
	virtual void U15() = 0;
	virtual void U16() = 0;
	virtual void U17() = 0;
	virtual void U18() = 0;
	virtual void U19() = 0;
	virtual void U20() = 0;
	virtual void U21() = 0;
	virtual void U22() = 0;
	virtual void U23() = 0;
	virtual void U24() = 0;
	virtual void U25() = 0;
	virtual void U26() = 0;
	virtual void U27() = 0;
	virtual void U28() = 0;
	virtual void U29() = 0;
	virtual void U30() = 0;
	virtual void RemoveTarget(cIGZUnknown *target) = 0;   // +0x7C
};

class cServiceRTPtr_00945D1A
{
public:
	cServiceRTPtr_00945D1A();
	~cServiceRTPtr_00945D1A();
	cIServiceRT_00945D1A *operator->() const { return p; }
	operator cIServiceRT_00945D1A *() const { return p; }
	cIServiceRT_00945D1A *p;
};

class cFreshCellPlayer_00945D1A : public cIFreshCellPlayer, public cBDD9D7A5Base
{
public:
	~cFreshCellPlayer_00945D1A();   // 0x00945CEE
	cFreshCellPlayer_00945D1A();
	cFreshCellPlayer_00945D1A(cBDD9D7A5Owner_00945D1A *owner);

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
	void UpdateVolume_00945D1A();                    // 0x00945820
	bool OnSoundState_00945D1A(cBDD9D7A5Data_00945D1A *data); // 0x00945C20

	uint32_t refCount;                      // +0x14
	cBDD9D7A5Owner_00945D1A *owner;                  // +0x18
	cRZAutoRefCount<cIBDD9D7A5Voice> voice; // +0x1C
	int32_t state;                          // +0x20
	cBDD9D7A5Data_00945D1A *data;                    // +0x24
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

#pragma code_seg(".text$00945D1A")
bool cFreshCellPlayer_00945D1A::Stop()
{
	if (sound)
		return OnSoundState_00945D1A(data);
	if (voice)
	{
		cServiceRTPtr_00945D1A service;
		if (service)
		{
			cIGZUnknown *target = 0;
			if (voice->QueryInterface(0x5B34F0AF, (void **)&target))
				service->RemoveTarget(target);
			if (target)
				target->Release();
		}
	}
	switch (state)
	{
	case 2:
		if (data->loops)
		{
			state = 3;
			if (voice)
				voice->PlayLooped(voice->GetState(), 0, data->loops, 1);
		}
		else
			Kill();
		return true;
	case 3:
		return true;
	default:
		state = 0;
		return true;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
