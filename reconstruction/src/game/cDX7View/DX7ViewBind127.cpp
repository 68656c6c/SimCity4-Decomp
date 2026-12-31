// nSGLDX7::cDX7View (/O2): glBindTexture-shaped method: binds a texture to the current stage and
// refreshes the stage's size and flag bits from the texture table. Names inferred.
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

#define B(o) (*(u8 *)((char *)this + (o)))
#define W(o) (*(u32 *)((char *)this + (o)))

#include "cDX7TexTable.h"

struct cDX7View
{
	void BindTexture(u32 target, u32 tex);
};

#pragma code_seg(".text$008DAF20")
void cDX7View::BindTexture(u32 target, u32 tex)
{
	int w, h;
	cDX7TexTable *tt = (cDX7TexTable *)((char *)this + 0x354);
	tt->GetSize(tex, (u32 *)&w, (u32 *)&h);
	*(u32 *)((char *)this + W(0x230) * 32 + 0x238) = tex;
	*(float *)((char *)this + W(0x230) * 32 + 0x23c) = (float)(w << 4);
	*(float *)((char *)this + (W(0x230) + 0x12) * 32) = (float)(h << 4);
	u32 flags = *((u8 *)this + W(0x230) * 32 + 0x254) & 1;
	if (tt->GetFlagC5(tex))
		flags |= 8;
	if (tt->GetParamC8(tex))
		flags |= 0x10;
	u8 c6, c7;
	tt->GetParamsC6C7(tex, &c6, &c7);
	if (c6)
		flags |= 2;
	if (c7)
		flags |= 4;
	u8 *p = (u8 *)this + W(0x230) * 32 + 0x254;
	if (*p != flags)
	{
		*p = (u8)flags;
		B(0x1ce) = 1;
	}
	B(0x1cf) = 1;
}
#pragma code_seg()
