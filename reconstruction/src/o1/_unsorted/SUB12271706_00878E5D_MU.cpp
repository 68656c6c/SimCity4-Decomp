// flags: o1
// Streaming sound channel (DirectSound) for a 3-D voice. The buffer holds 6 periods of `periods`
// chunks; XA files get chunk sizes rounded up to a multiple of 4.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
extern "C" void *__cdecl memset(void *, int, unsigned int);   // 0x009F1870

class __declspec(novtable) IStr_00878E5D_00878E5D : public cIGZUnknown {};
// cRZString as this function sees it (own name, so that the real class is not redefined)
class cRZString_00878E5D_00878E5D : public IStr_00878E5D_00878E5D, public std::string
{
public:
	cRZString_00878E5D_00878E5D(const cRZString_00878E5D_00878E5D &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);   // 0x00408BE0
	void MakeUpper();                                   // 0x0090EB8E
	cRZString_00878E5D_00878E5D Right(uint32_t count) const;     // 0x0090F4B3
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);
	virtual ~cRZString_00878E5D_00878E5D() {}
protected:
	uint32_t refCount;
};

struct sWaveFormat_00878E5D   // WAVEFORMATEX plus padding
{
	uint16_t formatTag, channels;
	uint32_t samplesPerSec;
	uint32_t avgBytesPerSec;   // +8
	uint16_t blockAlign, bitsPerSample;
	uint32_t extra;
};

class cISndSource_00878E5D : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00878E5D(); virtual void vfn_0x10_00878E5D(); virtual void vfn_0x14_00878E5D(); virtual void vfn_0x18_00878E5D();
	virtual void vfn_0x1c_00878E5D(); virtual void vfn_0x20_00878E5D(); virtual void vfn_0x24_00878E5D(); virtual void vfn_0x28_00878E5D();
	virtual void vfn_0x2c_00878E5D(); virtual void vfn_0x30_00878E5D(); virtual void vfn_0x34_00878E5D(); virtual void vfn_0x38_00878E5D();
	virtual void Rewind();   // +0x3c
	virtual const sWaveFormat_00878E5D *GetFormat();   // +0x40
};

template <class T> class cSndRef_00878E5D
{
public:
	cSndRef_00878E5D &operator=(const cSndRef_00878E5D &o);   // 0x00969FEA
	T *operator->() const { return p; }
	operator T *() const { return p; }
	T *p;
};

struct sSndStreamState_00878E5D
{
	cSndRef_00878E5D<cISndSource_00878E5D> source;
	uint32_t bufferBytes, chunkBytes, writePos, lastPlayPos, bytesRead, bytesPlayed;
	uint32_t endOfData;
	uint32_t playingOut, chunksLeft, field_0x28, field_0x2C, bufferPlaying, field_0x34, busy, field_0x3C, field_0x40;
	sSndStreamState_00878E5D();   // 0x008762D1
};

void *SndAlloc_00878E5D(uint32_t size);   // 0x005E55E0
void SndReportError_00878E5D(long hr);       // 0x00949ADE, an empty stub in this build (returns true)

struct sDSBufferDesc_00878E5D
{
	uint32_t size, flags, bufferBytes, reserved;
	sWaveFormat_00878E5D *format;
	uint32_t algorithm[4];
};

struct IDirectSoundBuffer_00878E5D
{
	virtual long __stdcall QueryInterface(const void *iid, void **out);
};
struct IDirectSound3DBuffer_00878E5D
{
	virtual long __stdcall QueryInterface(const void *iid, void **out);
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
	virtual long __stdcall vfn_0x0c_00878E5D(); virtual long __stdcall vfn_0x10_00878E5D(); virtual long __stdcall vfn_0x14_00878E5D();
	virtual long __stdcall vfn_0x18_00878E5D(); virtual long __stdcall vfn_0x1c_00878E5D(); virtual long __stdcall vfn_0x20_00878E5D();
	virtual long __stdcall vfn_0x24_00878E5D(); virtual long __stdcall vfn_0x28_00878E5D(); virtual long __stdcall vfn_0x2c_00878E5D();
	virtual long __stdcall vfn_0x30_00878E5D(); virtual long __stdcall vfn_0x34_00878E5D(); virtual long __stdcall vfn_0x38_00878E5D();
	virtual long __stdcall vfn_0x3c_00878E5D(); virtual long __stdcall vfn_0x40_00878E5D(); virtual long __stdcall vfn_0x44_00878E5D();
	virtual long __stdcall SetMode(uint32_t mode, uint32_t apply);   // +0x48
};
struct IDirectSound_00878E5D
{
	virtual long __stdcall QueryInterface(const void *iid, void **out);
	virtual unsigned long __stdcall AddRef();
	virtual unsigned long __stdcall Release();
	virtual long __stdcall CreateSoundBuffer(const sDSBufferDesc_00878E5D *desc, IDirectSoundBuffer_00878E5D **buffer, void *outer);   // +0x0c
};
extern IDirectSound_00878E5D *gSndDS_00878E5D;   // 0x00B54088
extern const char IID_IDirectSound3DBuffer_00878E5D[16];   // 0x00AED040

class cISndManager_00878E5D
{
public:
	virtual void vfn_0x00_00878E5D(); virtual void vfn_0x04_00878E5D(); virtual void vfn_0x08_00878E5D(); virtual void vfn_0x0c_00878E5D();
	virtual void vfn_0x10_00878E5D(); virtual void vfn_0x14_00878E5D(); virtual void vfn_0x18_00878E5D(); virtual void vfn_0x1c_00878E5D();
	virtual void vfn_0x20_00878E5D(); virtual void vfn_0x24_00878E5D(); virtual void vfn_0x28_00878E5D(); virtual void vfn_0x2c_00878E5D();
	virtual void vfn_0x30_00878E5D(); virtual void vfn_0x34_00878E5D(); virtual void vfn_0x38_00878E5D(); virtual void vfn_0x3c_00878E5D();
	virtual void vfn_0x40_00878E5D(); virtual void vfn_0x44_00878E5D();
	virtual bool IsEnabled();   // +0x48
};

// The 3-D version of the sound buffer class (vtable 0x00AC2E28); names inferred.
class cSndBuffer3D_00878E5D   // : cSndBuffer (vtable 0x00AC2C88)
{
public:
	virtual void vfn_0x00_00878E5D(); virtual void vfn_0x04_00878E5D(); virtual void vfn_0x08_00878E5D(); virtual void vfn_0x0c_00878E5D();
	virtual void vfn_0x10_00878E5D(); virtual void vfn_0x14_00878E5D(); virtual void vfn_0x18_00878E5D();
	virtual bool IsPlaying_00878E5D();   // +0x1c
	virtual void Stop_00878E5D();   // +0x20
	virtual void vfn_0x24_00878E5D(); virtual void vfn_0x28_00878E5D(); virtual void vfn_0x2c_00878E5D(); virtual void vfn_0x30_00878E5D();
	virtual void vfn_0x34_00878E5D(); virtual void vfn_0x38_00878E5D(); virtual void vfn_0x3c_00878E5D(); virtual void vfn_0x40_00878E5D();
	virtual void vfn_0x44_00878E5D(); virtual void vfn_0x48_00878E5D(); virtual void vfn_0x4c_00878E5D(); virtual void vfn_0x50_00878E5D();
	virtual void vfn_0x54_00878E5D(); virtual void vfn_0x58_00878E5D(); virtual void vfn_0x5c_00878E5D(); virtual void vfn_0x60_00878E5D();
	virtual void vfn_0x64_00878E5D(); virtual void vfn_0x68_00878E5D(); virtual void vfn_0x6c_00878E5D(); virtual void vfn_0x70_00878E5D();
	virtual void vfn_0x74_00878E5D(); virtual void vfn_0x78_00878E5D(); virtual void vfn_0x7c_00878E5D(); virtual void vfn_0x80_00878E5D();
	virtual void vfn_0x84_00878E5D(); virtual void vfn_0x88_00878E5D(); virtual void vfn_0x8c_00878E5D(); virtual void vfn_0x90_00878E5D();
	virtual void vfn_0x94_00878E5D();
	virtual bool OpenSource_00878E5D();   // +0x98
	virtual void vfn_0x9c_00878E5D(); virtual void vfn_0xa0_00878E5D(); virtual void vfn_0xa4_00878E5D();
	virtual void ReleaseBuffer_00878E5D();   // +0xa8
	virtual void vfn_0xac_00878E5D(); virtual void vfn_0xb0_00878E5D(); virtual void vfn_0xb4_00878E5D(); virtual void vfn_0xb8_00878E5D();
	virtual void vfn_0xbc_00878E5D(); virtual void vfn_0xc0_00878E5D(); virtual void vfn_0xc4_00878E5D();
	virtual bool CreateBuffer(bool restart);   // +0xc8, 0x00878E5D

	uint8_t pad_0x04[0x18 - 4];
	cSndRef_00878E5D<cISndSource_00878E5D> source;   // +0x18
	uint8_t pad_0x1c[0x34 - 0x1c];
	cRZString_00878E5D_00878E5D fileName;   // +0x34
	uint8_t pad_0x48[0x60 - 0x48];
	int32_t priority;   // +0x60
	uint8_t pad_0x64[0x80 - 0x64];
	IDirectSoundBuffer_00878E5D *buffer;   // +0x80
	uint8_t pad_0x84[0xa0 - 0x84];
	uint32_t bufferBytes;   // +0xa0
	sWaveFormat_00878E5D format;   // +0xa4
	sSndStreamState_00878E5D *stream;   // +0xb8
	uint32_t pad_0xbc;
	uint32_t periods;   // +0xc0
	uint8_t pad_0xc4[0xd0 - 0xc4];
	cISndManager_00878E5D *manager;   // +0xd0
	uint8_t pad_0xd4[0xdc - 0xd4];
	IDirectSound3DBuffer_00878E5D *buffer3D;   // +0xdc
	uint8_t pad_0xe0[0xfc - 0xe0];
	bool headRelative;   // +0xfc
};

// (Re)creates the stream state and the DirectSound buffer for the current
// source. A sound that is already playing is stopped first if restart is set;
// otherwise the call fails. Returns true without a buffer if sound is off.
#pragma code_seg(".text$00878E5D")
bool cSndBuffer3D_00878E5D::CreateBuffer(bool restart)
{
	if (!manager->IsEnabled())
		return true;
	if (IsPlaying_00878E5D())
	{
		if (restart)
			Stop_00878E5D();
		else
			return false;
	}
	if (!stream)
		stream = new (SndAlloc_00878E5D(sizeof(sSndStreamState_00878E5D))) sSndStreamState_00878E5D;
	if (!stream)
		return false;
	stream->bufferBytes = 0;
	stream->chunkBytes = 0;
	stream->writePos = 0;
	stream->lastPlayPos = 0;
	stream->bytesPlayed = 0;
	stream->bytesRead = 0;
	stream->endOfData = 1;
	stream->playingOut = 0;
	stream->chunksLeft = 0;
	stream->field_0x28 = 0;
	stream->busy = 0;
	stream->bufferPlaying = 0;
	stream->field_0x2C = 0;
	stream->field_0x34 = 0;
	if (source)
		source->Rewind();
	if (!source && !OpenSource_00878E5D())
		return false;
	stream->source = source;
	format = *stream->source->GetFormat();
	if (buffer)
		ReleaseBuffer_00878E5D();
	stream->bufferBytes = (format.avgBytesPerSec / 8 * 512 / 128) * periods * 6;
	stream->chunkBytes = stream->bufferBytes / (periods * 6);

	cRZString_00878E5D_00878E5D ext(fileName.Right(4));
	ext.MakeUpper();
	bool isXA = ext.Right(2) == "XA";
	if (isXA && (stream->chunkBytes & 3))
		stream->chunkBytes = stream->chunkBytes - (stream->chunkBytes & 3) + 4;
	stream->bufferBytes = stream->chunkBytes * periods * 6;
	bufferBytes = stream->bufferBytes;

	sDSBufferDesc_00878E5D desc;
	memset(&desc, 0, sizeof(desc));
	desc.size = sizeof(desc);
	desc.flags = 0x100e0;
	desc.bufferBytes = stream->bufferBytes;
	desc.format = &format;
	// DSBCAPS flags; only voices with a low priority value get DSBCAPS_LOCSOFTWARE
	if (priority < 0x40)
		desc.flags = 0x100e8;
	else
		desc.flags = 0x100e0;
	desc.flags &= ~0x40;     // no DSBCAPS_CTRLPAN on a 3-D buffer
	desc.flags |= 0x20010;   // DSBCAPS_MUTE3DATMAXDISTANCE | DSBCAPS_CTRL3D
	long hr = gSndDS_00878E5D->CreateSoundBuffer(&desc, &buffer, 0);
	if (hr)
	{
		SndReportError_00878E5D(hr);
		return false;
	}
	if (buffer->QueryInterface(IID_IDirectSound3DBuffer_00878E5D, (void **)&buffer3D))
		buffer3D = 0;
	if (headRelative)
	{
		hr = buffer3D->SetMode(1, 0);   // DS3DMODE_HEADRELATIVE, DS3D_IMMEDIATE
		SndReportError_00878E5D(hr);
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
