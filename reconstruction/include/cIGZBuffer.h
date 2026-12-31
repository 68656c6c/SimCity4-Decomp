#ifndef SC4_CIGZBUFFER_H
#define SC4_CIGZBUFFER_H
// cIGZBuffer: a bitmap in memory (IID 0x20732180), 40 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables/interfaces.tsv.
// Many sources declare two partial copies: "cIGZWinSurface" (slots 3 to 27) and "cIGZBuffer" (slots 30 and 31) are this one class.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"
#include "cRZRect.h"

class cIGZBufferHardwareCache;

struct cGZBufferColorType
{
	cGZBufferColorType(int32_t type);   // 0x0044A490
	// Both values are constants at the calls, for example (9, 32) at 0x007C1670, (1, 0) at 0x00798710, (3, 16) at 0x00453240, (2, 8) at 0x007AEDD0.
	cGZBufferColorType(int32_t type, uint32_t bitsPerPixel) : type(type), bitsPerPixel(bitsPerPixel) {}
	// Member by member: the original builds the argument of Init in place, through a pointer to it (0x0079B0E0, 0x007AEDD0, 0x007C1670).
	cGZBufferColorType(const cGZBufferColorType &other) : type(other.type), bitsPerPixel(other.bitsPerPixel) {}

	int32_t type;
	uint32_t bitsPerPixel;
};

class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(int32_t width, int32_t height, cGZBufferColorType colorType) = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool Uninitialize() = 0;
	virtual bool Lock(uint32_t flags) = 0;   // slot 6
	virtual bool Unlock(uint32_t flags) = 0;
	virtual bool IsLocked() const = 0;
	virtual int32_t Width() const = 0;   // slot 9
	virtual int32_t Height() const = 0;
	virtual cRZRect *GetBufferArea() const = 0;   // slot 12
	virtual void GetBufferArea(cRZRect &area) const = 0;   // slot 11
	virtual uint32_t GetMemoryUsage() const = 0;
	virtual cGZBufferColorType GetColorType() const = 0;   // slot 15
	virtual void GetColorType(cGZBufferColorType &colorType) const = 0;   // slot 14
	virtual uint32_t GetBitsPerPixel() const = 0;
	virtual uint32_t GetBytesPerPixel() const = 0;
	virtual bool Fill(uint32_t color, const cRZRect &area, cRZRect *filledArea) = 0;   // slot 20
	virtual bool Fill(uint32_t color, int32_t left, int32_t top, int32_t right, int32_t bottom, cRZRect *filledArea) = 0;   // slot 19; 0x0082B2F0 makes a cRZRect of the four
	virtual bool Fill(uint32_t color, cRZRect *filledArea) = 0;   // slot 18
	virtual uint32_t GetPixel(uint32_t x, uint32_t y) const = 0;   // slot 21
	virtual void SetPixel(uint32_t x, uint32_t y, uint32_t color) = 0;
	virtual void SetTransparency(uint32_t color) = 0;   // slot 23
	virtual bool GetTransparency() const = 0;   // slot 24; the callers test the low byte only (0x0099BBCD)
	virtual bool IsPixelTransparent(uint32_t x, uint32_t y) = 0;
	virtual bool GetTransparentColor(uint32_t &color) const = 0;
	virtual void RemoveTransparency() = 0;   // slot 27
	virtual bool DrawLine(int32_t, int32_t, int32_t, int32_t, int32_t, uint32_t) = 0;
	virtual bool Blt(cIGZBuffer *source, const cRZRect &sourceArea, const cRZRect &targetArea, const cRZRect *) = 0;
	virtual uint32_t ConvertRGBValueToNative(uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 30
	virtual bool ConvertNativeValueToRGB(uint32_t color, uint8_t &red, uint8_t &green, uint8_t &blue) = 0;
	virtual uint32_t ConvertRGBAValueToNative(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha) = 0;
	virtual bool ConvertNativeValueToRGBA(uint32_t color, uint8_t &red, uint8_t &green, uint8_t &blue, uint8_t &alpha) = 0;
	virtual void *GetColorSurfaceBits() = 0;   // slot 34
	virtual uint32_t GetColorSurfaceStride() = 0;
	virtual uint32_t GetChangeCounter() = 0;
	virtual cIGZBufferHardwareCache *GetHardwareCache() = 0;
	virtual bool SetHardwareCache(cIGZBufferHardwareCache *cache) = 0;
	virtual bool IsReady() = 0;   // slot 39
};

#endif
