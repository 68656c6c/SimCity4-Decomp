// flags: o1
// cHitChannel (named after the Mac build; interface 0x206077D2, vtable 0x00AD3FC0,
// constructor 0x0093FE12): a sound object with six interfaces: 0x206077D2
// (primary), 0x306077D2 (+4, 0x00AD3F78), 0x5B34F0AF (+8, 0x00AD3F64), a
// property store 0xFD584467 (+0xC, 0x00AD3F40), 0xAA11A64F (+0x10,
// 0x00AD3F30) and 0x09D002D2 (+0x14, 0x00AD3F1C). Most accessors get or set a
// property by ID through the store, or forward to the player object at +0x24.
// All names are inferred.
// (f182: replacement copy of src/o1/SndObject206077D2b.cpp adding UpdateVolPan 0x0093F136, SetRegisterVal 0x0093FD3C and SetRegisterFloat 0x0093FD99.)
#include <list>
#include "cRZAutoRefCount.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"

#include <new>
#include "cHitChannel.h"
#include "gzcom.h"
#include "cIGZService3AF85BB7.h"
#include "cIPropMap.h"
#include "cISndObject28.h"
#include "cISndPlayer.h"
#include "cSndValue.h"

uint32_t SndPropertyIdFromIndex(uint32_t index);   // 0x009377C9

template <class T, uint32_t iid, uint32_t srvid>
class cRZSysServPtrGameB
{
public:
	cRZSysServPtrGameB();
	~cRZSysServPtrGameB();
	operator T*() const { return srv; }
	T *operator->() const { return srv; }
protected:
	T *srv;
};
// the property map implementation (constructor 0x00939237, size 0x18)
class cPropMapImpl
{
public:
	cPropMapImpl();
	uint32_t data[6];
};
cIGZCOM *GZCOM();   // 0x0090DDF1
class cISndIdSource2 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void GetIdA(uint32_t *id) = 0;   // +0x24
	virtual void Unused10() = 0;
	virtual void GetIdB(uint32_t *id) = 0;   // +0x2C
};
class cISndObject28b : public cIGZUnknown
{
public:
	virtual bool Attach(cIGZUnknown *object, uint32_t mode) = 0;   // +0x0C
};

#pragma code_seg(".text$0093ED2C")
void cHitChannel::GetPosition(float *x, float *y, float *z)
{
	if (x)
		*x = (float)(int)GetRegisterVal(0xFFCC4D2D);
	if (y)
		*y = (float)(int)GetRegisterVal(0xFF4A01D6);
	if (z)
		*z = (float)(int)GetRegisterVal(0xFF469820);
}

#pragma code_seg(".text$0093ED8D")
bool cHitChannel::SetPosition(float x, float y, float z)
{
	SetRegisterVal(0xFFCC4D2D, (uint32_t)x, false);
	SetRegisterVal(0xFF4A01D6, (uint32_t)y, false);
	SetRegisterVal(0xFF469820, (uint32_t)z, false);
	return true;
}

#pragma code_seg(".text$0093EDE1")
void cHitChannel::Pos06(float *x, float *y, float *z)
{
	if (x)
		*x = (float)(int)GetRegisterVal(0xFF444C9A);
	if (y)
		*y = (float)(int)GetRegisterVal(0xFFC20061);
	if (z)
		*z = (float)(int)GetRegisterVal(0xFFCE9997);
}

#pragma code_seg(".text$0093EE42")
bool cHitChannel::Pos07(float x, float y, float z)
{
	SetRegisterVal(0xFF444C9A, (uint32_t)x, false);
	SetRegisterVal(0xFFC20061, (uint32_t)y, false);
	SetRegisterVal(0xFFCE9997, (uint32_t)z, false);
	return true;
}

#pragma code_seg(".text$0093EE96")
void cHitChannel::Pos08(float *ax, float *ay, float *az, float *bx, float *by, float *bz)
{
	if (bx)
		*bx = (float)(int)GetRegisterVal(0xFF444C9A);
	if (by)
		*by = (float)(int)GetRegisterVal(0xFFC20061);
	if (bz)
		*bz = (float)(int)GetRegisterVal(0xFFCE9997);
	if (ax)
		*ax = (float)(int)GetRegisterVal(0xFFCC4D2D);
	if (ay)
		*ay = (float)(int)GetRegisterVal(0xFF4A01D6);
	if (az)
		*az = (float)(int)GetRegisterVal(0xFF469820);
}

#pragma code_seg(".text$0093EF4B")
bool cHitChannel::Pos09(float ax, float ay, float az, float bx, float by, float bz)
{
	SetRegisterVal(0xFF444C9A, (uint32_t)bx, false);
	SetRegisterVal(0xFFC20061, (uint32_t)by, false);
	SetRegisterVal(0xFFCE9997, (uint32_t)bz, false);
	SetRegisterVal(0xFFCC4D2D, (uint32_t)ax, false);
	SetRegisterVal(0xFF4A01D6, (uint32_t)ay, false);
	SetRegisterVal(0xFF469820, (uint32_t)bz, false);   // (the original passes bz here, az is unused)
	return true;
}

#pragma code_seg(".text$0093F687")
bool cHitChannel::Prepare()
{
	if (!player)
		CreatePlayer();
	((cISndObject28b *)(cISndObject28 *)object28)->Attach(object2C, 2);
	UpdateVolPan();
	UpdatePitch();
	return true;
}

#pragma code_seg(".text$0093F806")
bool cHitChannel::NoteOn()
{
	Prepare();
	if (player)
	{
		if (!Load())
			return false;
		bool flag = GetRegisterVal(0xFFF7B8DF) != 0;
		player->Set06(value1C, flag, 1);
	}
	return true;
}

#pragma code_seg(".text$0093F84D")
bool cHitChannel::Load()
{
	bool result = true;
	Prepare();
	if (player)
	{
		result = player->Query14();
		Prepare();
		UpdatePitch();
	}
	return result;
}

#pragma code_seg(".text$0093F07E")
bool cHitChannel::UpdatePitch()
{
	if (player && player->IsPaused())
	{
		float scale = 1.0f;
		cIPropertyStore *store = this;
		if (store->HasRegisterVal(0xFF3071B9))
			scale = store->GetRegisterFloat(0xFF3071B9);
		int failed = 0;
		if (store->HasRegisterVal(0xFF099DB2))
		{
			uint32_t current = store->GetRegisterVal(0xFF099DB2);
			failed = player->Set27((uint32_t)((int)current * scale));
		}
		else
		{
			uint32_t current = player->Get26();
			store->SetRegisterVal(0xFF099DB2, (uint32_t)((int)current * scale), true);
		}
		return failed == 0;
	}
	return false;
}
#pragma code_seg()

#pragma code_seg(".text$0093F87C")
cHitChannel::~cHitChannel()
{
	if (player)
		player->Disconnect();
	player = 0;
	object30 = 0;
	object2C = 0;
	object28 = 0;
}
#pragma code_seg()

#pragma code_seg(".text$0093FE12")
cHitChannel::cHitChannel()
	: refCount(0), value1C(0x400), flag20(false)
{
	cRZAutoRefCount<cIPropMap> map((cIPropMap *)new cPropMapImpl);
	stores.push_back(map);
	cRZSysServPtrGameB<cIGZService3AF85BB7, 0x3AF85BB7, 0x1AF85BFB> service;
	object30 = service;
}
#pragma code_seg()

#pragma code_seg(".text$0093F304")
bool cHitChannel::CreatePlayer()
{
	uint32_t id;
	if (GetRegisterVal(0xFFCC156F))
		((cISndIdSource2 *)(cIGZUnknown *)object30)->GetIdB(&id);
	else
		((cISndIdSource2 *)(cIGZUnknown *)object30)->GetIdA(&id);
	GZCOM()->GetClassObject(id, 0x206077D2, player.AsPPVoid());
	if (player)
	{
		player->Reset();
		player->QueryInterface(0x09D002D2, object28.AsPPVoid());
	}
	if (GetRegisterVal(0xFFCC156F))
	{
		cRZAutoRefCountL<cI306077D2> iface;
		player->QueryInterface(0x306077D2, (void **)&iface.p);
		iface->SetFlagCAA344(GetRegisterVal(0xFFCAA344) != 0);
		if (GetRegisterVal(0xFFAAB623))
			iface->SetValueAB623((float)(int)GetRegisterVal(0xFFAAB623));
		if (GetRegisterVal(0xFFA6A614))
			iface->SetValueA6A614((float)(int)GetRegisterVal(0xFFA6A614));
	}
	return object28 != 0;
}
#pragma code_seg()

#pragma code_seg(".text$0093F136")
bool cHitChannel::UpdateVolPan()
{
	if (player)
	{
		cIPropertyStore *store = this;
		if (store->GetRegisterVal(0xFFCC156F))
		{
			cI306077D2 *iface = 0;
			if (player && player->QueryInterface(0x306077D2, (void **)&iface) && iface)
			{
				iface->SetValueAB623((float)(int)store->GetRegisterVal(0xFFAAB623));
				float v = (float)(int)store->GetRegisterVal(0xFFA6A614);
				if (v == 0.0f)
					v = 100000.0f;
				iface->SetValueA6A614(v);
				float x = (float)(int)store->GetRegisterVal(0xFFCC4D2D);
				float y = (float)(int)store->GetRegisterVal(0xFF4A01D6);
				float z = (float)(int)store->GetRegisterVal(0xFF469820);
				iface->SetPosition(x, y, z);
				x = (float)(int)store->GetRegisterVal(0xFF444C9A);
				y = (float)(int)store->GetRegisterVal(0xFFC20061);
				z = (float)(int)store->GetRegisterVal(0xFFCE9997);
				iface->Pos07(x, y, z);
				iface->Release();
			}
		}
		else
			player->Set25(store->GetRegisterVal(0xFF3EC880));
		int a = (int)store->GetRegisterVal(0xFF90AAC8);
		int b = (int)store->GetRegisterVal(0xFF53DBF3);
		value1C = a * b / 0x400;
		player->Set21(value1C);
	}
	return true;
}
#pragma code_seg(".text$0093FD3C")
bool cHitChannel::SetRegisterVal(uint32_t id, uint32_t newValue, bool quiet)
{
	uint32_t key = id;
	if (key <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(key);
		if (mapped)
			key = mapped;
	}
	cIPropMap *m = stores.front();
	m->Insert(key, cSndUint32Value(newValue));
	bool r = true;
	if (!quiet)
		r = NotifyChanged(key);
	return r;
}

#pragma code_seg(".text$0093FD99")
bool cHitChannel::SetRegisterFloat(uint32_t id, float newValue, bool quiet)
{
	uint32_t key = id;
	if (key <= 0xFF)
	{
		uint32_t mapped = SndPropertyIdFromIndex(key);
		if (mapped)
			key = mapped;
	}
	cIPropMap *m = stores.front();
	m->Insert(key, cSndFloatValue(newValue));
	bool r = true;
	if (!quiet)
		r = NotifyChanged(key);
	return r;
}
#pragma code_seg()
