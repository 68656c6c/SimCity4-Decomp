// flags: o1
// cGZWin (name inferred): the framework's window base class behind_009C4840 the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "models/RZSysServPtr.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMessageFilter.h"
#include "cIGZWinMgr.h"
#include "cIGZFontService.h"
#include "cGZWin.h"
#include "cIGZSpinnerFont.h"
#include "cIGZSpinnerImage.h"
#include "cIGZVariant.h"
#include "cIGZWinSpinner.h"
#include "cRZTimer.h"
#include "cGZWinSpinner.h"

// (a packed colour, opaque white unless set)
struct cRZColor32_009C4840
{
	cRZColor32_009C4840() : value(0xFFFFFFFF) {}
	operator uint32_t() const { return value; }
	cRZColor32_009C4840 &operator=(uint32_t v) { value = v; return *this; }
	uint32_t value;
};

class cIGZKeyboard_009C4840;

typedef bool (*EnumChildrenCallback)(cIGZWin *parent, uint32_t id, void *object, void *context);
typedef bool (*SortChildrenCallback)(cIGZWin *a, cIGZWin *b, void *context);
typedef bool (*EnumParamsCallback)(cIGZWin *win, uint32_t key, cIGZVariant *value, void *context);

// the children, with a count of walks in progress: a list replaced while it

struct cGZPixelFormat_009C4840
{
	cGZPixelFormat_009C4840(int32_t type);   // 0x0044A490
	cGZPixelFormat_009C4840(const cGZPixelFormat_009C4840 &other);
	int32_t type;
	uint32_t bitsPerPixel;
};

// (a drawing target at +0x64)
class cIGZWinSurface_009C4840 : public cIGZUnknown
{
public:
	virtual bool Create(int32_t width, int32_t height, cGZPixelFormat_009C4840 format) = 0;   // slot 3
	virtual void Reset() = 0;                      // slot 4
	virtual void Unused05() = 0;
	virtual bool Lock(uint32_t flags) = 0;     // slot 6
	virtual void Unlock(uint32_t flags) = 0;   // slot 7
	virtual void Unused08() = 0; virtual void Unused09() = 0; virtual void Unused10() = 0;
	virtual void Unused11() = 0; virtual void Unused12() = 0; virtual void Unused13() = 0;
	virtual void Unused14() = 0; virtual void Unused15() = 0; virtual void Unused16() = 0;
	virtual void Unused17() = 0; virtual void Unused18() = 0; virtual void Unused19() = 0;
	virtual void Unused20() = 0; virtual void Unused21() = 0; virtual void Unused22() = 0;
	virtual void SetEffect(void *effect) = 0;     // slot 23
	virtual bool IsValid() = 0;                    // slot 24
	virtual bool Plot(int32_t a, int32_t b) = 0;   // slot 25
	virtual void Unused26() = 0;
	virtual void ClearEffect() = 0;                // slot 27
};

// (the graphics system and draw buffers make colours: slots 34 and 30)

class cIGZWinSurfaceFactory_009C4840 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0;
	virtual bool CreateSurface(cIGZWinSurface_009C4840 **surface, int32_t width, int32_t height, uint32_t flags) = 0;   // slot 5
};

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZWinSurfaceFactory_009C4840, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C4840
{
	cFontColor_009C4840() : value(0xFF000000) {}
	uint32_t value;
};

template <class T_009C4840>
class cRZAutoRefCountA_009C4840 : public cRZAutoRefCount<T_009C4840>
{
public:
	cRZAutoRefCountA_009C4840 &Assign(T_009C4840 *obj);   // 0x005447B0 (shared by all instances)
};

#pragma code_seg(".text$009C4840")
bool cGZWinSpinner::calc_mouse_pos(int32_t *pos, int32_t x, int32_t z)
{
    if (!IsPointInWindowWindowCoordinates(x, z))
    {
        *pos = 0;
        return false;
    }
    int32_t half = GetH() / 2;
    int32_t type = spinnerType;
    if (type == 0 || (type == 1 && x >= GetW() - buttonWidth) || (type != 1 && x <= buttonWidth))
        *pos = (z >= half) + 1;
    else
        *pos = 0;
    return true;
}
#pragma code_seg()
