// flags: o1
// Saves a rectangle of a surface as a 32-bit image: the pixels are converted to
// ARGB in a work buffer and handed to the image encoder (class and member names
// inferred; declarations shared with F170_gimexpix.cpp and GimexCodec.cpp).
#include <string.h>
#include <vector>
#include "cRZFile.h"
#include "cIGimexSurface.h"
#include "cIGimexCodec.h"

class cClassCA316C55_0090BD07
{
public:
	virtual void P0(); virtual void P1();
	virtual uint32_t Release();
	virtual void P3(); virtual void P4(); virtual void P5();
	virtual bool Begin(int kind, int one);          // 6 (+0x18)
	virtual bool Write(void *desc, void *buf, unsigned rowBytes);   // 7 (+0x1C)
	virtual void End();                             // 8 (+0x20)
};
struct GBmpDesc_0090BD07
{
	int f0;
	int size;
	int kind;
	int f0c;
	int width;
	int height;
	int bpp;
	int bpp2;
	int f20;
	int f24;
	char pad_0x028[0x428 - 0x28];
	int f428;
	int f42c;
	int f430;
	int dataSize;
	int alphaBits;
	int rBits;
	int gBits;
	int bBits;
	char pad_0x448[0x2a70 - 0x448];
};

class cClassA2FFB5D3_0090BD07
{
public:
	bool ReadSurface(cIGimexSurface *surf, const GRect *rect, GBmpDesc_0090BD07 *desc, void *buf);   // 0x0090BA37
	bool SaveWith(cClassCA316C55_0090BD07 *p, int kind, cIGimexSurface *surf, const GRect *rect, unsigned e);   // 0x0090BD07 (SaveWithWriter in the Mac build)

	char pad_0x00[0x18];       // two interface bases and the reference count
	unsigned field18;          // +0x18
	bool field1C;              // +0x1C
	tRZFileBuffer bufA;    // +0x20
	tRZFileBuffer bufB;    // +0x2C
};

#pragma code_seg(".text$0090BD07")
bool cClassA2FFB5D3_0090BD07::SaveWith(cClassCA316C55_0090BD07 *p, int kind, cIGimexSurface *surf, const GRect *rect, unsigned e)
{
	bool result = false;
	if (p->Begin(kind, 1))
	{
		GBmpDesc_0090BD07 desc;
		memset(&desc, 0, sizeof(desc));
		int width = rect->right - rect->left;
		int height = rect->bottom - rect->top;
		desc.size = sizeof(desc);
		desc.kind = 0x157;
		desc.f0c = 0;
		desc.width = width;
		desc.height = height;
		desc.bpp = 0x20;
		desc.bpp2 = 0x20;
		bool alpha = false;   // set before SetInfo: the original keeps it in bl across the call
		GSurfInfo info;
		info.format = 3;
		info.bits = 0x10;
		surf->SetInfo(&info);
		switch (info.format)
		{
		case 6:
		case 7:
		case 9:
			alpha = true;
			break;
		}
		desc.alphaBits = alpha ? 8 : 0;
		desc.gBits = 8;
		desc.rBits = 8;
		desc.bBits = 8;
		desc.dataSize = height * width * 4;
		desc.f430 = e;
		desc.f24 = 0;
		desc.f428 = 0;
		bufA.ResizeNotInline(desc.bpp / 8 * height * width);
		memset(&bufA[0], 0, bufA.size());
		ReadSurface(surf, rect, &desc, &bufA[0]);
		result = p->Write(&desc, &bufA[0], desc.bpp * desc.width / 8);
	}
	p->End();
	p->Release();
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
