// Vertex buffer entry of the Direct3D 7 driver: copy constructor.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
typedef unsigned int uint32_t;

namespace nSGLDX7
{
class IUnk7_008895B0
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
class IDDraw7_008895B0;
class ID3D7_008895B0;

class cSurfPtr_008895B0
{
public:
	cSurfPtr_008895B0(const cSurfPtr_008895B0 &o) : p(o.p) { if (p) p->AddRef(); }
	~cSurfPtr_008895B0() { if (p) p->Release(); }
	IUnk7_008895B0 *p;
};

struct sTexEntry_008895B0   // one vertex buffer, 0x30 bytes
{
	sTexEntry_008895B0(const sTexEntry_008895B0 &o);
	IDDraw7_008895B0 *dd;           // +0x00
	ID3D7_008895B0 *d3d;            // +0x04
	cSurfPtr_008895B0 vb;           // +0x08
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

#pragma code_seg(".text$008895B0")
sTexEntry_008895B0::sTexEntry_008895B0(const sTexEntry_008895B0 &o)
	: dd(o.dd), d3d(o.d3d), vb(o.vb), capacity(o.capacity), fmt(o.fmt), caps(o.caps), lockPtr(o.lockPtr),
	  cursor(o.cursor), start(o.start), batchStart(o.batchStart), stride(o.stride), discard(o.discard), locked(o.locked)
{
}

#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
