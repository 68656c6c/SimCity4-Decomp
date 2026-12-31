#ifndef SC4_CIGZPIECANVAS_H
#define SC4_CIGZPIECANVAS_H

#include "gzcom.h"

struct cRZRect;

class cIGZPieCanvas : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual bool Lock(uint32_t flag) = 0;     // 6
	virtual void Unlock(uint32_t flag) = 0;   // 7
	virtual bool IsLocked() = 0;              // 8
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Slot18(uint32_t a, const cRZRect *r) = 0;   // 0x48
	virtual void Unused19() = 0; virtual void Unused20() = 0; virtual void Unused21() = 0;
	virtual void Unused22() = 0; virtual void Unused23() = 0; virtual void Unused24() = 0;
	virtual void Unused25() = 0; virtual void Unused26() = 0; virtual void Unused27() = 0;
	virtual bool Slot28(int32_t a, int32_t b, int32_t c, int32_t d, cIGZUnknown *e, int32_t f) = 0;   // 0x70
	virtual bool Slot29(cIGZUnknown *bmp, const cRZRect *src, const cRZRect *dst, int32_t d) = 0;   // 0x74
};

#endif
