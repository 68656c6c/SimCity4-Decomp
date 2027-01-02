// flags: o1
// cHW-area helpers: a cRZString-derived entry with an XH member at +0x14 and
// three owned cRZString copies at +0x28/+0x2C/+0x30 (names inferred).
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

struct XH { char b[0x14]; XH() {} XH(const XH &o); };   // 0x8FEF6A (defined in another file)

class cH7Ent
{
public:
	cH7Ent(const cRZString &src, const XH &x);   // 0x8FFD2D
	void SetP28(const cRZString *src);   // 0x8FFE8F
	void SetP2C(const cRZString *src);   // 0x8FFEB8
	void SetP30(const cRZString *src);   // 0x8FFEE1
	cRZString base;
	XH xh;
	cRZString *p28, *p2c, *p30;
};

#pragma code_seg(".text$008FFD2D")
cH7Ent::cH7Ent(const cRZString &src, const XH &x) : base(src, 0, (uint32_t)-1), xh(x)
{
}

#pragma code_seg(".text$008FFE8F")
void cH7Ent::SetP28(const cRZString *src)
{
	p28 = new cRZString(*src, 0, (uint32_t)-1);
}

#pragma code_seg(".text$008FFEB8")
void cH7Ent::SetP2C(const cRZString *src)
{
	p2c = new cRZString(*src, 0, (uint32_t)-1);
}

#pragma code_seg(".text$008FFEE1")
void cH7Ent::SetP30(const cRZString *src)
{
	p30 = new cRZString(*src, 0, (uint32_t)-1);
}
#pragma code_seg()
