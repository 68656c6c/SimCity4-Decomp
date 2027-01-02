// flags: o1
#include "gzcom.h"
#include "cRZRect.h"

struct cGZPixelFmt2 { int32_t type; uint32_t bitsPerPixel; };
// (a drawing buffer: the slots used by the blend routine)
class cIGZBlendBuf : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; 
	virtual bool Lock(uint32_t flags) = 0;     // 6
	virtual void Unlock(uint32_t flags) = 0;   // 7
	virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0; virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0; 
	virtual cGZPixelFmt2 GetPixelFormat() = 0;   // 15
	virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0; virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0; virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0; virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; 
	virtual uint32_t MakeColor(uint8_t red, uint8_t green, uint8_t blue) = 0;   // 30
	virtual void UnmakeColor(uint32_t color, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // 31
	virtual void U32() = 0; virtual void U33() = 0; 
	virtual uint8_t *GetBits() = 0;       // 34
	virtual uint32_t GetPitch() = 0;       // 35
};

#pragma code_seg(".text$009B2FE0")
bool __cdecl BlendMask16(cIGZBlendBuf *dst, cIGZBlendBuf *mask, const cRZRect *rect, const cRZPoint *at)
{
	bool ok = false;
	bool result;
	uint8_t b, g, r;
	if (!dst->Lock(0x8040))
		return false;
	if (!mask->Lock(0x8040))
		result = false;
	else
	{
		if (dst->GetPixelFormat().bitsPerPixel == 16)
		{
			int32_t skipB;
			int32_t skipA;
			uint32_t half;
			uint8_t *rowEnd;
			int32_t pitchB;
			uint16_t *d;
			int32_t width = rect->right - rect->left;
			pitchB = mask->GetPitch();
			half = dst->GetPitch() >> 1;
			skipA = half - width;
			skipB = pitchB - width;
			d = (uint16_t *)dst->GetBits() + (at->y * half + at->x);
			uint8_t *s = mask->GetBits() + rect->top * pitchB + rect->left;
			rowEnd = s + width;
			uint8_t *end = s + (rect->bottom - rect->top) * pitchB;
			int32_t scale = 0x80;
			while (s < end)
			{
				while (s < rowEnd)
				{
					dst->UnmakeColor(*d, r, g, b);
					if (*s >= 0x84)
					{
						r += (*s - scale) * (0xff - r) / scale;
						g += (*s - scale) * (0xff - g) / scale;
						b += (*s - scale) * (0xff - b) / scale;
					}
					else if (*s <= 0x7c)
					{
						r = *s * r / scale;
						g = *s * g / scale;
						b = *s * b / scale;
					}
					*d = (uint16_t)dst->MakeColor(r, g, b);
					d++;
					s++;
				}
				d += skipA;
				s += skipB;
				rowEnd += pitchB;
			}
			ok = true;
		}
		mask->Unlock(0x8040);
		result = ok;
	}
	dst->Unlock(0x8040);
	return result;
}
#pragma code_seg()
