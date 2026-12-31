#ifndef SC4_CDX7OBJ_H
#define SC4_CDX7OBJ_H

typedef unsigned int u32;

struct cDX7Obj   // the whole driver object (base of the +8 view)
{
	void Fn8E1F00();                                   // 0x008E1F00
	void Fn8E0100();                                   // 0x008E0100 (flushes pending state)
	void Fn8DB8D0();                                   // 0x008DB8D0 (derives the viewport transform)
	void Fn8DC160(u32 x0, u32 y0, u32 x1, u32 y1);     // 0x008DC160 (applies a clip rectangle)
};

#endif
