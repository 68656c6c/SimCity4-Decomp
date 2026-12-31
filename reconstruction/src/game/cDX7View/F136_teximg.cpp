// nSGLDX7::cDX7View texture upload (/O2), the glTexImage2D-shaped method: checks the level's size
// against the stage's texture record, resizes if needed and uploads. Names inferred.
typedef unsigned char u8;
typedef unsigned int u32;
typedef int i32;

#include "cDX7Obj.h"

struct cTexMgr
{
	void GetSize(u32 index, i32 *w, i32 *h);                                      // 0x008DE900
	bool Fn8DEB20(u32 tex, i32 w, i32 h);                                         // 0x008DEB20
	bool Fn8DF870(u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10);   // 0x008DF870
};

struct cDX7View
{
	void TexImage2D(u32 target, i32 level, u32 ifmt, i32 width, i32 height, u32 border, u32 format, u32 type, const void *pixels);
	char unknown_0x00[0x190]; u32 field_0x190; char unknown_0x194[0x9c]; u32 field_0x230; char unknown_0x234[0x164]; u32 field_0x398;
};

#pragma code_seg(".text$008DB030")
void cDX7View::TexImage2D(u32 target, i32 level, u32 ifmt, i32 width, i32 height, u32 border, u32 format, u32 type, const void *pixels)
{
	((cDX7Obj *)((char *)this - 8))->Fn8E0100();
	i32 rowLength = field_0x190 ? field_0x190 : width;
	i32 w, h;
	cTexMgr *tm = (cTexMgr *)((char *)this + 0x354);
	tm->GetSize(*(u32 *)((char *)this + field_0x230 * 32 + 0x238), &w, &h);
	if (w && h)
	{
		w = ((w - 1) >> level) + 1;
		h = ((h - 1) >> level) + 1;
	}
	if (w == width && h == height
		&& tm->Fn8DEB20(*(u32 *)((char *)this + field_0x230 * 32 + 0x238), width << level, height << level))
	{
		if (pixels)
		{
			if (!tm->Fn8DF870(*(u32 *)((char *)this + field_0x230 * 32 + 0x238), level, 0, 0, width, height, format, type, (u32)pixels, rowLength))
				field_0x398 = 3;
		}
		*(float *)((char *)this + field_0x230 * 32 + 0x23c) = (float)(width << (level + 4));
		*(float *)((char *)this + (field_0x230 + 0x12) * 32) = (float)(height << (level + 4));
		return;
	}
	field_0x398 = 3;
}
#pragma code_seg()
