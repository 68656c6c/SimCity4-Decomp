#include <math.h>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cRZRect.h"

// slots are named after their vtable offset
struct cGZBufferFormat_007AD400
{
	int type;
	int depth;
	cGZBufferFormat_007AD400(int aType, int aDepth) : type(aType), depth(aDepth) {}
	cGZBufferFormat_007AD400(const cGZBufferFormat_007AD400 &other) : type(other.type), depth(other.depth) {}
};
class cIGZBuffer
{
public:
	virtual void vfn_0x00();
	virtual unsigned int AddRef();
	virtual unsigned int Release();
	virtual bool Init(int width, int height, cGZBufferFormat_007AD400 format);   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool Lock(unsigned int flags);                 // +0x18
	virtual void Unlock(unsigned int flags);               // +0x1c
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual const cRZRect *GetBufferArea();                      // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual unsigned int GetPixel(int x, int y);           // +0x54
	virtual void SetPixel(int x, int y, unsigned int color);   // +0x58
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
	virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
	virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84();
	virtual void *GetColorSurfaceBits();                               // +0x88
	virtual int GetColorSurfaceStride();                               // +0x8c
};
class cIGZGraphicSystem
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool CreateBuffer(cIGZBuffer **buffer);        // +0x0c
};
struct cSpriteImage_007AD400
{
	char pad_0x00[0x10];
	float mOffsetX;                       // +0x10
	float mOffsetY;                       // +0x14
	int field_0x18;
	cRZAutoRefCount<cIGZBuffer> mColor;   // +0x1c
	cRZAutoRefCount<cIGZBuffer> mMask;    // +0x20
	cRZAutoRefCount<cIGZBuffer> mShadowColor;   // +0x24
	cRZAutoRefCount<cIGZBuffer> mShadowMask;    // +0x28
	cRZAutoRefCount<cIGZBuffer> mComposite;     // +0x2c
	char pad_0x30[0x14];
	std::vector<unsigned long> mSpans;            // +0x44
	std::vector<unsigned long> mSpans0x10;        // +0x50
	std::vector<unsigned long> mSpans0x08;        // +0x5c
	int mCenterX;                         // +0x68
	int mCenterY;                         // +0x6c
};
bool ShiftImage_007AD400(cIGZBuffer *source, cIGZBuffer **result, double shiftX, double shiftY);   // 0x7AE3D0

#pragma code_seg(".text$007ABCD0")
// Moves the low byte of each mask pixel to the alpha byte of the color pixel at the same place.
// codegen-only: static; with external linkage the code differs from the binary.
static __declspec(noinline) void MoveMaskToAlpha_007AD400(cIGZBuffer *color, cIGZBuffer *mask)
{
	if (color->Lock(0x8080))
	{
		if (mask->Lock(0x800))
		{
			const cRZRect *first = mask->GetBufferArea();   // both rectangles come from the mask
			const cRZRect *second = mask->GetBufferArea();
			int width = std::min(first->Width(), second->Width());
			int height = std::min(first->Height(), second->Height());
			for (int y = 0; y < height; y++)
			{
				for (int x = 0; x < width; x++)
					color->SetPixel(x, y, (color->GetPixel(x, y) & 0xffffff) + (mask->GetPixel(x, y) << 24));
			}
			mask->Unlock(0x800);
		}
		color->Unlock(0x8080);
	}
}
#pragma code_seg()

#pragma code_seg(".text$007AD400")
// Lists where the channel at the given bit position is set: (row << 16) + column at the start and at the end of each
// run and, on request, the channel's values of the run after its end.
static __declspec(noinline) void CreateSpanList_007AD400(cIGZBuffer *image, int shift, bool addValues, std::vector<unsigned long> &spans)
{
	spans.clear();
	if (image->Lock(0x800))
	{
		const cRZRect *rect = image->GetBufferArea();
		int width = rect->Width();
		int height = rect->Height();
		for (int y = 0; y < height; ++y)
		{
			const unsigned long *row = reinterpret_cast<const unsigned long *>(static_cast<char *>(image->GetColorSurfaceBits()) + image->GetColorSurfaceStride() * y);
			bool inSpan = false;
			int start;
			int x;
			for (x = 0; x < width; ++x)
			{
				if (static_cast<unsigned char>(row[x] >> shift))
				{
					if (!inSpan)
					{
						spans.push_back((y << 16) + x);
						start = x;
					}
					inSpan = true;
				}
				else
				{
					if (inSpan)
					{
						spans.push_back((y << 16) + x);
						if (addValues)
						{
							while (start < x)
								spans.push_back((row[start++] >> shift) & 0xff);
						}
					}
					inSpan = false;
				}
			}
			if (inSpan)
			{
				spans.push_back((y << 16) + x);
				if (addValues)
				{
					while (start < x)
						spans.push_back((row[start++] >> shift) & 0xff);
				}
			}
		}
	}
}
#pragma code_seg()

#pragma code_seg(".text$007AA6A0")
// The alpha-weighted center of a 16-bit mask, the middle of the image when nothing is opaque.
static __declspec(noinline) void GetOpaqueCenter_007AD400(cIGZBuffer *image, int *centerX, int *centerY)
{
	cRZRect rect = *image->GetBufferArea();
	__int64 sumX = 0;
	__int64 sumY = 0;
	__int64 sumAlpha = 0;
	if (image->Lock(0x40))
	{
		for (int y = 0; y < rect.bottom; ++y)
		{
			const unsigned short *row = reinterpret_cast<const unsigned short *>(static_cast<char *>(image->GetColorSurfaceBits()) + image->GetColorSurfaceStride() * y);
			int rowX = 0;
			int rowY = 0;
			int rowAlpha = 0;
			for (int x = 0; x < rect.right; ++x)
			{
				int alpha = row[x] >> 8;
				if (alpha)
				{
					rowX += alpha * x;
					rowY += alpha * y;
					rowAlpha += alpha;
				}
			}
			sumX += rowX;
			sumY += rowY;
			sumAlpha += rowAlpha;
		}
		image->Unlock(0x40);
		if (sumAlpha > 0)
		{
			__int64 half = sumAlpha / 2;
			*centerX = static_cast<int>((sumX + half) / sumAlpha);
			*centerY = static_cast<int>((sumY + half) / sumAlpha);
			return;
		}
	}
	*centerX = rect.right / 2;
	*centerY = rect.bottom / 2;
}
#pragma code_seg()

class cSpriteImageBuilder_007AD400
{
public:
	void Build(cSpriteImage_007AD400 *sprite);

private:
	char pad_0x000[0x154];
	cIGZGraphicSystem *mGraphicSystem;   // +0x154
};
#pragma code_seg(".text$007AE510")
void cSpriteImageBuilder_007AD400::Build(cSpriteImage_007AD400 *sprite)
{
	cRZAutoRefCount<cIGZBuffer> color(sprite->mColor.p);
	cRZAutoRefCount<cIGZBuffer> mask(sprite->mMask.p);
	double shiftX = sprite->mOffsetX;
	double shiftY = sprite->mOffsetY;
	shiftX = 1.0 - (shiftX - floor(shiftX));
	shiftY = 1.0 - (shiftY - floor(shiftY));
	ShiftImage_007AD400(mask, reinterpret_cast<cIGZBuffer **>(sprite->mMask.AsPPVoid()), shiftX, shiftY);
	ShiftImage_007AD400(color, reinterpret_cast<cIGZBuffer **>(sprite->mColor.AsPPVoid()), shiftX, shiftY);
	if (sprite->mShadowColor && sprite->mShadowMask)
	{
		cRZAutoRefCount<cIGZBuffer> shadowColor_007AD400(sprite->mShadowColor.p);
		cRZAutoRefCount<cIGZBuffer> shadowMask_007AD400(sprite->mShadowMask.p);
		ShiftImage_007AD400(shadowColor_007AD400, reinterpret_cast<cIGZBuffer **>(sprite->mShadowColor.AsPPVoid()), shiftX, shiftY);
		ShiftImage_007AD400(shadowMask_007AD400, reinterpret_cast<cIGZBuffer **>(sprite->mShadowMask.AsPPVoid()), shiftX, shiftY);
	}
	cIGZGraphicSystem *graphicSystem = mGraphicSystem;
	if (graphicSystem->CreateBuffer(reinterpret_cast<cIGZBuffer **>(sprite->mComposite.AsPPVoid())))
	{
		const cRZRect *rect = sprite->mColor->GetBufferArea();
		if (!sprite->mComposite->Init(rect->Width(), rect->Height(), cGZBufferFormat_007AD400(9, 32)))
			sprite->mComposite = 0;
	}
	MoveMaskToAlpha_007AD400(sprite->mColor, sprite->mMask);
	CreateSpanList_007AD400(sprite->mMask, 0, false, sprite->mSpans);
	CreateSpanList_007AD400(sprite->mMask, 8, true, sprite->mSpans0x08);
	CreateSpanList_007AD400(sprite->mMask, 16, true, sprite->mSpans0x10);
	if (sprite->mShadowColor && sprite->mShadowMask)
		MoveMaskToAlpha_007AD400(sprite->mShadowColor, sprite->mShadowMask);
	GetOpaqueCenter_007AD400(sprite->mMask, &sprite->mCenterX, &sprite->mCenterY);
}
#pragma code_seg()
