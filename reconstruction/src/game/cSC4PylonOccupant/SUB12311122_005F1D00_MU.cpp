#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include "models/RZString.h"
#include <math.h>
#include "cIGZFont.h"

struct cGZBufferFormat
{
	int colorType;
	int bitsPerPixel;
	cGZBufferFormat(int type, int bits) : colorType(type), bitsPerPixel(bits) {}
	cGZBufferFormat(const cGZBufferFormat &other) : colorType(other.colorType), bitsPerPixel(other.bitsPerPixel) {}
};
class cIGZBuffer
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04();
	virtual void Release();                                                 // +0x08
	virtual bool Init(int width, int height, cGZBufferFormat format);       // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool Lock(int flags);                                           // +0x18
	virtual void Unlock(int flags);                                         // +0x1c
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void Fill(int color, int area);                                 // +0x48
};
class cIGZGraphicSystem
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool CreateBuffer(cIGZBuffer **buffer);                         // +0x0c
};
class cIGZWinFontManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual cIGZFont *GetFont(unsigned int style);                          // +0x14
};
cIGZGraphicSystem *RZ_GS();                                                 // 0x913C1A
cIGZWinFontManager *RZ_WCM();                                               // 0x913C72
cRZString *RZSprintf(cRZString *out, const char *format, ...);              // 0x90F574
int GetNearestPowerOfTwo(int value);                                        // 0x6046B0
class cIGZGDriver;
void ReleaseCurrentTexture(cIGZGDriver *driver, int texture);               // 0x604690
char SetupTexture(cIGZBuffer *buffer, cIGZGDriver *driver, int *texture, int, int, int, int);   // 0x6046D0
extern cIGZGDriver *DAT_00b43ca4;

// Texture name with its two operations; class and names are inferred (the address of the member is kept in a register).
class cTextureHolder
{
public:
	void Release()
	{
		if (mTexture)
		{
			ReleaseCurrentTexture(DAT_00b43ca4, mTexture);
			mTexture = 0;
		}
	}
	void Create(cIGZBuffer *buffer)
	{
		if (DAT_00b43ca4)
			SetupTexture(buffer, DAT_00b43ca4, &mTexture, 1, 0, 0, 0);
	}
	int mTexture;
};

struct cSC4CameraScale
{
	char pad_0x00[0x18];
	float pitch;                                                            // +0x18
	float ToWorld(float pixels);                                            // 0x7F6690
};
extern cSC4CameraScale *DAT_00b43dd8;

// Rectangle class inferred from the 16-byte frame area whose last two fields hold the text size.
struct cTextRect { int left, top, right, bottom; };
struct cTexturedVertex { float x, y, z, u, v; };

class cSC4PylonOccupant
{
public:
	void BuildCallNumberTexture(float unused, float height);
	char pad_0x00[0x14c];
	unsigned short mCallNumber;                                             // +0x14c
	cTextureHolder mTexture;                                                // +0x150
	cTexturedVertex mVertices[4];                                           // +0x154
};

// halving in a function of its own: found by trial
inline float Half(float value)
{
	return value * 0.5f;
}

// Draws the call number into a texture and places the four vertices of its label above the pylon.
#pragma code_seg(".text$005F1D00")
void cSC4PylonOccupant::BuildCallNumberTexture(float, float height)
{
	int size = 32;
	cRZString text;
	cIGZGraphicSystem *graphics = RZ_GS();
	cIGZFont *font = RZ_WCM()->GetFont(0x68963c4c);
	cSC4CameraScale *camera = DAT_00b43dd8;
	font->AddRef();
	int antialiasing = font->GetAntialiasing();
	font->SetAntialiasing(3);
	static_cast<cIGZString &>(text) = *RZSprintf(&text, "%d", mCallNumber);
	cTextRect area;
	area.left = 0;
	area.top = 0;
	area.right = font->GetStringWidth(text.data(), text.size());
	area.bottom = font->CharHeight(text.data(), text.size());
	if (area.right > 32 || area.bottom > 32)
		size = area.right > area.bottom ? GetNearestPowerOfTwo(area.right) : GetNearestPowerOfTwo(area.bottom);
	mTexture.Release();
	cIGZBuffer *buffer;
	if (graphics && graphics->CreateBuffer(&buffer))
	{
		if (buffer->Init(size, size, cGZBufferFormat(9, 32)))
		{
			if (buffer->Lock(0x8001))
			{
				buffer->Fill(0, 0);
				buffer->Unlock(0x8001);
			}
			font->DrawTextLine(buffer, area.left, area.top, text.data(), text.size(), 0xff000000, 0x8000000, 0, 0);
			mTexture.Create(buffer);
		}
		buffer->Release();
	}

	float pixelHeight = camera->ToWorld(14.0f);
	float offset = camera->ToWorld(9.0f);
	float pitch = camera->pitch;   // the next line reads the member again: found by trial
	float labelHeight = pixelHeight / cosf(camera->pitch);
	float halfWidth = Half(camera->ToWorld((float)area.right));
	float top = height - labelHeight;
	// a statement of its own, with the brackets: found by trial
	top -= (offset / cosf(pitch));
	float texel = 1.0f / size;

	// the explicit casts in the texture coordinates: found by trial
	mVertices[0].x = -halfWidth;
	mVertices[0].y = top;
	mVertices[0].z = 0.01f;
	mVertices[0].u = ((float)area.left) * texel;
	mVertices[0].v = ((float)area.top) * texel;
	mVertices[1].x = -halfWidth;
	mVertices[1].y = top - labelHeight;
	mVertices[1].z = 0.01f;
	mVertices[1].u = ((float)area.left) * texel;
	mVertices[1].v = ((float)area.bottom) * texel;
	mVertices[2].x = halfWidth;
	mVertices[2].y = top - labelHeight;
	mVertices[2].z = 0.01f;
	mVertices[2].u = ((float)area.right) * texel;
	mVertices[2].v = ((float)area.bottom) * texel;
	mVertices[3].x = halfWidth;
	mVertices[3].y = top;
	mVertices[3].z = 0.01f;
	mVertices[3].u = ((float)area.right) * texel;
	mVertices[3].v = ((float)area.top) * texel;

	font->SetAntialiasing(antialiasing);
	font->Release();
}
#pragma code_seg()
