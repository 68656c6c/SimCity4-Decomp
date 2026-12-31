// Vertex buffer entry of the Direct3D 7 driver: (re)creates the buffer; count 0 only releases it.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
typedef unsigned int uint32_t;

namespace nSGLDX7
{
uint32_t VertexFormatToFVF_008896B0(uint32_t format);

class IUnk7_008896B0
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
class IDDraw7_008896B0 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0;
    virtual long __stdcall TestCooperativeLevel() = 0; };
class ID3D7_008896B0 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual long __stdcall CreateVertexBuffer(void *desc, IUnk7_008896B0 **vb, uint32_t flags) = 0; };

class cSurfPtr_008896B0   // reference-counted interface pointer
{
public:
	void Reset()
	{
		if (p)
		{
			IUnk7_008896B0 *t = p;
			p = 0;
			t->Release();
		}
	}
	IUnk7_008896B0 *p;
};

struct sTexEntry_008896B0   // one vertex buffer, 0x30 bytes
{
	long Create(int count);
	IDDraw7_008896B0 *dd;           // +0x00
	ID3D7_008896B0 *d3d;            // +0x04
	cSurfPtr_008896B0 vb;           // +0x08
	int capacity;          // +0x0C
	uint32_t fmt;          // +0x10
	uint32_t caps;         // +0x14
	void *lockPtr;         // +0x18
	int cursor;            // +0x1C
	int start;             // +0x20
	int batchStart;        // +0x24
	uint32_t stride;       // +0x28
	bool discard;          // +0x2C
	bool locked;           // +0x2D
};

#pragma code_seg(".text$008896B0")
long sTexEntry_008896B0::Create(int count)
{
	capacity = count;
	cursor = 0;
	lockPtr = 0;
	discard = false;
	vb.Reset();
	if (count != 0)
	{
		if (dd->TestCooperativeLevel() < 0)
			return 0x80004005;
		struct { uint32_t size, caps, fvf, count; } desc;
		desc.size = 0x10;
		desc.caps = caps;
		desc.fvf = VertexFormatToFVF_008896B0(fmt);
		desc.count = capacity;
		vb.Reset();
		long hr = d3d->CreateVertexBuffer(&desc, &vb.p, 0);
		if (hr < 0)
		{
			capacity = 0;
			vb.Reset();
			return hr;
		}
	}
	return 0;
}

#pragma code_seg()
}
