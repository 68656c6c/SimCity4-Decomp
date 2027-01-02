// flags: o1
// Bitmap row converters of the image factory classes (inferred): they copy the
// pixel rows of a DIB (bottom-up, rows padded to 4 bytes) into a drawing buffer
// held at +0x1C of the converter object.
#include "gzcom.h"
#include <string>
#include "cRZString.h"

template<int N> struct Idx {};
template<int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template<> struct Fill<2> { virtual void f(Idx<2>) = 0; virtual void g(Idx<3>) = 0; };

struct tRdStream : Fill<5>
{
	virtual bool ReadU8(uint8_t *p) = 0;     // +0x14
	virtual void s6() = 0; virtual void s7() = 0; virtual void s8() = 0;
	virtual bool ReadU16(uint16_t *p) = 0;   // +0x24
};

int __cdecl ReadTgaHeader(uint8_t *h, tRdStream *s);

// the buffer holder interface at +0x18 of the converter (vtable 0x00AD8F10)
struct tBufHolder
{
	void *vptr;
	cIGZUnknown *buffer;     // +4
	cIGZUnknown *GetBuffer();
	void SetBuffer(cIGZUnknown *b);
};

// a 0x14-byte image header (TGA layout, inferred) read field by field
#pragma code_seg(".text$009778F8")
int __cdecl ReadTgaHeader(uint8_t *h, tRdStream *s)
{
	if (s->ReadU8(h) && s->ReadU8(h + 1) && s->ReadU8(h + 2)
		&& s->ReadU16((uint16_t *)(h + 4)) && s->ReadU16((uint16_t *)(h + 6))
		&& s->ReadU8(h + 8) && s->ReadU16((uint16_t *)(h + 10))
		&& s->ReadU16((uint16_t *)(h + 12)) && s->ReadU16((uint16_t *)(h + 14))
		&& s->ReadU16((uint16_t *)(h + 16)) && s->ReadU8(h + 18) && s->ReadU8(h + 19))
		return 1;
	return 0;
}

struct tNameSink : Fill<14>
{
	virtual void SetName(cIGZString &s) = 0;   // +0x38
};

struct tNamer
{
	bool DebugClassTag(tNameSink *o);
};

// (the string is the label "cSC3Buffer : ")
#pragma code_seg(".text$009781EF")
bool tNamer::DebugClassTag(tNameSink *o)
{
	cRZString text("cSC3Buffer : ");
	o->SetName(text);
	return true;
}

// image factory (vtable 0x00AD8EE0; the codec interface is its second base, +0x10)
struct tFacBase
{
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x00975436
	virtual uint32_t AddRef();
	char pad[0x0C];
};

struct tCodecBase
{
	virtual void c0();
};

class tImgFactory : public tFacBase, public tCodecBase
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
};

#pragma code_seg(".text$00977215")
bool tImgFactory::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 0x656DDC26)
	{
		*out = static_cast<tCodecBase *>(this);
		AddRef();
		return true;
	}
	return tFacBase::QueryInterface(iid, out);
}

// the codec interface at +0x10 (vtable 0x00AD8EBC): image size setter
struct tCodecSize
{
	uint32_t pad[1];
	int32_t w;     // +4
	int32_t h;     // +8
	void SetColorType(int32_t a, int32_t b);
};

#pragma code_seg(".text$00978097")
void tCodecSize::SetColorType(int32_t a, int32_t b)
{
	w = a;
	h = b;
}

#pragma code_seg(".text$009779C9")
cIGZUnknown *tBufHolder::GetBuffer()
{
	if (buffer)
		buffer->AddRef();
	return buffer;
}

#pragma code_seg(".text$009779DF")
void tBufHolder::SetBuffer(cIGZUnknown *b)
{
	if (b)
		b->AddRef();
	if (buffer)
		buffer->Release();
	buffer = b;
}
#pragma code_seg()
