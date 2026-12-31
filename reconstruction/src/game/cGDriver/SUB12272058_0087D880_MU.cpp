// The OpenGL graphics driver ("Maxis 3D GDriver"): the snapshot extension copies a part of the back buffer into an image.
#include "GLDriver.h"

// The image object CopyColorBuffer() fills (names of the slots inferred from their use here).
struct cGZBufferColorType
{
	uint32_t type;   // 9 = 32-bit ARGB (inferred)
	uint32_t bits;
	cGZBufferColorType(uint32_t t, uint32_t b) : type(t), bits(b) {}
	cGZBufferColorType(const cGZBufferColorType &o) : type(o.type), bits(o.bits) {}
};
class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(uint32_t width, uint32_t height, cGZBufferColorType colorType) = 0;   // 3
	virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual bool Lock(uint32_t flags) = 0;   // 6
	virtual void Unlock(uint32_t flags) = 0;   // 7
	virtual void vfn_0x20() = 0;
	virtual int32_t Width() = 0;    // 9
	virtual int32_t Height() = 0;   // 10
	virtual void vfn_0x2c() = 0; virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
	virtual void GetColorType(cGZBufferColorType *colorType) = 0;   // 14
	virtual void vfn_0x3c() = 0; virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0; virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0;
	virtual void SetPixel(int32_t x, int32_t y, uint32_t color) = 0;   // 22
	virtual void vfn_0x5c() = 0; virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0; virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0; virtual void vfn_0x80() = 0; virtual void vfn_0x84() = 0; virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0; virtual void vfn_0x90() = 0; virtual void vfn_0x94() = 0; virtual void vfn_0x98() = 0;
	virtual bool IsInitialized() = 0;   // 39
};
class cIGZGraphicSystem : public cIGZUnknown
{
public:
	virtual void CreateBuffer(cIGZBuffer **buffer) = 0;   // 3
};
cIGZGraphicSystem *RZGetGraphicSystem();   // 0x00913C1A

namespace nSGLGL
{
#pragma code_seg(".text$0087D880")

cIGZBuffer *cGDriver::CopyColorBuffer(int32_t x, int32_t y, int32_t width, int32_t height, cIGZBuffer *out)
{
	GLint vp[4];
	glGetIntegerv(GL_VIEWPORT, vp);
	int32_t vh = vp[3];
	int32_t x2 = x + width;
	int32_t y2 = y + height;
	if (x < 0)
		x = 0;
	if (y < 0)
		y = 0;
	if (x2 > vp[2])
		x2 = vp[2];
	if (y2 > vp[3])
		y2 = vp[3];
	width = x2 - x;
	height = y2 - y;
	uint32_t bytes = width * height * 3;
	uint8_t *pixels = static_cast<uint8_t *>(operator new(bytes));
	if (!pixels)
		return out;
	RZGetGraphicSystem();
	if (out && out->IsInitialized())
	{
		cGZBufferColorType info(3, 0x10);
		out->GetColorType(&info);
		if (info.type != 9)
			return 0;   // pixels is not freed here (as in the original)
		int32_t bw = out->Width();
		int32_t bh = out->Height();
		if (width > bw)
			width = bw;
		if (height > bh)
			height = bh;
	}
	if (!out)
	{
		cIGZGraphicSystem *gs = RZGetGraphicSystem();
		if (gs)
			gs->CreateBuffer(&out);
	}
	if (out)
	{
		memset(pixels, 0, bytes);
		glReadBuffer(GL_BACK);
		glPixelStorei(GL_PACK_ALIGNMENT, 1);
		glReadPixels(x, vh - y - height, width, height, GL_RGB, GL_UNSIGNED_BYTE, pixels);
		if ((out->IsInitialized() || out->Init(width, height, cGZBufferColorType(9, 0x20))) && out->Lock(0x8080))
		{
			uint8_t *p = pixels;
			for (int32_t yy = height - 1; yy >= 0; yy--)
			{
				for (int32_t xx = 0; xx < width; xx++)
				{
					out->SetPixel(xx, yy, ((p[0] + 0xFF00u) * 256 + p[1]) * 256 + p[2]);
					p += 3;
				}
			}
			out->Unlock(0x8080);
		}
	}
	operator delete(pixels);
	return out;
}

#pragma code_seg()
}  // namespace nSGLGL
