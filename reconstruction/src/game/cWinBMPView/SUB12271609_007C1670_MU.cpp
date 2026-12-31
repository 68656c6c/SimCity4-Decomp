#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
#include "cIGZFramework.h"
#include "cGZWin.h"

class cIGZString;
struct cGZBufferFormat_007C1670
{
	int type, bitsPerPixel;
	cGZBufferFormat_007C1670(int t, int bits) : type(t), bitsPerPixel(bits) {}
	cGZBufferFormat_007C1670(const cGZBufferFormat_007C1670 &src) : type(src.type), bitsPerPixel(src.bitsPerPixel) {}  // the argument is copied into the call area member by member
};
class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(int width, int height, cGZBufferFormat_007C1670 format);            // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual uint32_t Width();                                                    // +0x24
	virtual uint32_t Height();                                                   // +0x28
};
class cIGZGraphicSystem : public cIGZUnknown // interface 0x0073283c
{
public:
	virtual bool CreateBuffer(cIGZBuffer **buffer);                              // +0x0c
};
cIGZFramework *RZGetFramework();                                                     // 0x008793EC
template <class T, uint32_t iid, uint32_t srvid> class cRZSysServPtr
{
public:
	cRZSysServPtr() : service(0)
	{
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(srvid, iid, (void **)&service);
	}
	~cRZSysServPtr();                                                            // 0x004495C0
	T *operator->() const { return service; }

private:
	T *service;
};
typedef cRZSysServPtr<cIGZGraphicSystem, 0x0073283c, 0xc416025c> cGraphicSystemServicePtr_007C1670;

bool Resample_007C1670(cIGZBuffer *target, cIGZBuffer *source);                         // 0x007C1500

class cIGZWinBMP_007C1670                           // at +0xd8
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void SetBMP_007C1670(cIGZBuffer *buffer);                                     // +0x10
};
class cGZWinBMP_007C1670 : public cGZWin, public cIGZWinBMP_007C1670                                   // 0xfc bytes
{
public:
	char pad_0xdc[0x20];
};
class cIGZWinBMPView_007C1670                       // at +0xfc
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void SetBMP_007C1670(cIGZBuffer *buffer);                                     // +0x2c
	virtual bool SetBMPFromFile(const cIGZString &path);                         // +0x30
};
class cWinBMPView_007C1670 : public cGZWinBMP_007C1670, public cIGZWinBMPView_007C1670
{
public:
	virtual void SetBMP_007C1670(cIGZBuffer *buffer);                                     // 0x007C0B50
	virtual bool SetBMPFromFile(const cIGZString &path);
	bool field_0x100, field_0x101;
	bool fitToWindow;                  // +0x102
};
class cIGZGimexFactory_007C1670 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual bool LoadFromFile(const cIGZString &path, cIGZBuffer **buffer, int format);  // +0x10
};
extern cIGZGimexFactory_007C1670 *gGimexFactory_007C1670;                                              // 0x00B4E1DC
cIGZCOM *GZCOM();                                                                    // 0x0090DDF1
// 0x007BFD60, the only caller is below; its body has to be visible for the same reason
inline bool LoadBufferFromFile_007C1670(cIGZBuffer **buffer, const cIGZString &path)
{
	if (buffer)
	{
		*buffer = 0;
		cIGZBuffer *loaded = 0;
		if (!gGimexFactory_007C1670)
			GZCOM()->GetClassObject(0xa2ffb5d3, 0x2ffbb60, (void **)&gGimexFactory_007C1670);
		if (gGimexFactory_007C1670 && gGimexFactory_007C1670->LoadFromFile(path, &loaded, 9))
		{
			*buffer = loaded;
			return loaded != 0;
		}
	}
	return false;
}
#pragma code_seg(".text$007C1670")
bool cWinBMPView_007C1670::SetBMPFromFile(const cIGZString &path)
{
	cRZAutoRefCount<cIGZBuffer> buffer;
	if (LoadBufferFromFile_007C1670(buffer.AsPPObj(), path))
	{
		if (fitToWindow)
		{
			float bufferWidth = (float)buffer->Width();
			float windowWidth = (float)GetW();
			float bufferHeight = (float)buffer->Height();
			float windowHeight = (float)GetH();
			cRZAutoRefCount<cIGZBuffer> scaled;
			float scaleX = windowWidth / bufferWidth;
			float scaleY = windowHeight / bufferHeight;
			if (scaleX < 1.0f || scaleY < 1.0f)
			{
				// The temporary service pointer in this condition is what leaves the zero store to [esp+0x20] at the
				// start of the function: its construction flag, which is never read.
				if (cGraphicSystemServicePtr_007C1670()->CreateBuffer(scaled.AsPPObj())
					&& scaled->Init((int)windowWidth, (int)windowHeight, cGZBufferFormat_007C1670(9, 32)))
				{
					Resample_007C1670(scaled, buffer);
					buffer = scaled;
				}
			}
		}
		SetBMP_007C1670(buffer);
		return true;
	}
	SetBMP_007C1670(0);
	return false;
}
#pragma code_seg()
