// flags: o1
// Lazy service acquisition of a window-like object (names inferred).
#include "gzcom.h"
#include "models/RZSysServPtr.h"

class cISrcU;
class cIGZServiceC1085722;
struct RefH { cISrcU *p; RefH &Assign5447B0(cISrcU *q); };
cISrcU *GetSvc913BC3();

struct LazySvc {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void m1c(bool a);
	char pad_0x4[0x28 - 4];
	char b28, b29;
	char unknown_0x2a[2];
	RefH r2c, r30;
	bool Init();
};

#pragma code_seg(".text$009939C1")
bool LazySvc::Init()
{
	if (!b28)
	{
		b28 = 1;
		cRZSysServPtrGame<cIGZServiceC1085722, 0xC1085722, 0x64063387> sp;
		r2c.Assign5447B0((cISrcU *)(cIGZServiceC1085722 *)sp);
		r30.Assign5447B0(GetSvc913BC3());
		if (b29)
		{
			b29 = 0;
			m1c(true);
		}
	}
	return true;
}
#pragma code_seg()
