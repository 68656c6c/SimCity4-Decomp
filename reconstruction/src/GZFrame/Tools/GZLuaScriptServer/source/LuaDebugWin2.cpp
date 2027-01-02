#include "cGZMessage.h"
#include "cWinV.h"
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

class cIGZWinMgr; class cIGZKeyboard; class cIGZWin; class cIGZString; struct cRZRect; struct cRZPoint;
class cIGZWinKeyAccelerator; class cIGZCursor; class cIGZWinDraw; class cIGZBuffer; class cIGZVariant;
class cIGZWinMessageFilter;
typedef void *EnumChildrenCallback; typedef void *SortChildrenCallback; typedef void *EnumParamsCallback;
typedef int int32_t;

#include "cRZAutoRefCount.h"

struct cI8 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual int s8(uint32_t) = 0; };
struct cSubA { void fn8AF280(bool); void fn8AF3C0(bool); void fn8AF500(bool); };

struct Obj5 : cWinV
{
	bool BaseDoMessage(cGZMessage *m);
	bool BaseShutdown();
	bool IsInitialized();
	bool Shutdown_008AFB70();
	void fn8AFBE0(cIGZUnknown *a, cIGZUnknown *b);
	int fn8AF910();
	void fn8AFC40();
	void fn8AFC70();
	void fn8AFCE0();
	bool DoMessage_008AFC50(cGZMessage *m);
};

#pragma code_seg(".text$008AF910")
int Obj5::fn8AF910()
{
	return FLD(cI8 *, 0x12c)->s8(FLD(uint32_t, 0x138));
}

#pragma code_seg(".text$008AFB70")
bool Obj5::Shutdown_008AFB70()
{
	if (IsInitialized())
	{
		FLD(cRZAutoRefCount<cIGZUnknown>, 0x128) = 0;
		FLD(cRZAutoRefCount<cIGZUnknown>, 0x12c) = 0;
		FLD(cRZAutoRefCount<cIGZUnknown>, 0x130) = 0;
		FLD(cRZAutoRefCount<cIGZUnknown>, 0x134) = 0;
	}
	return BaseShutdown();
}

#pragma code_seg(".text$008AFBE0")
void Obj5::fn8AFBE0(cIGZUnknown *a, cIGZUnknown *b)
{
	FLD(cRZAutoRefCount<cIGZUnknown>, 0x12c) = a;
	FLD(cRZAutoRefCount<cIGZUnknown>, 0x130) = b;
}

#pragma code_seg(".text$008AFC40")
void Obj5::fn8AFC40()
{
	FLD(cSubA *, 0x12c)->fn8AF280(false);
}

#pragma code_seg(".text$008AFC50")
bool Obj5::DoMessage_008AFC50(cGZMessage *m)
{
	if (m->type != 0x9a1552d4)
		return BaseDoMessage(m);
	return true;
}

#pragma code_seg(".text$008AFC70")
void Obj5::fn8AFC70()
{
	FLD(cSubA *, 0x12c)->fn8AF3C0(false);
}

#pragma code_seg(".text$008AFCE0")
void Obj5::fn8AFCE0()
{
	FLD(cSubA *, 0x12c)->fn8AF500(false);
}
#pragma code_seg()
