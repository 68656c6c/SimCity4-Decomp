// Vertex buffer entry of the Direct3D 7 driver: assignment.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
typedef unsigned int uint32_t;

namespace nSGLDX7
{
class IUnk7_00889620
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
class IDDraw7_00889620;
class ID3D7_00889620;

class cSurfPtr_00889620
{
public:
	cSurfPtr_00889620 &operator=(const cSurfPtr_00889620 &o)
	{
		if (&o != this)
		{
			IUnk7_00889620 *q = o.p;
			IUnk7_00889620 *old = p;
			if (q != old)
			{
				if (q)
					q->AddRef();
				p = q;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	IUnk7_00889620 *p;
};

struct sTexEntry_00889620   // one vertex buffer, 0x30 bytes
{
	sTexEntry_00889620 &operator=(const sTexEntry_00889620 &o);
	IDDraw7_00889620 *dd;           // +0x00
	ID3D7_00889620 *d3d;            // +0x04
	cSurfPtr_00889620 vb;           // +0x08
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

#pragma code_seg(".text$00889620")
sTexEntry_00889620 &sTexEntry_00889620::operator=(const sTexEntry_00889620 &o)
{
	dd = o.dd;
	d3d = o.d3d;
	vb = o.vb;
	capacity = o.capacity;
	fmt = o.fmt;
	caps = o.caps;
	lockPtr = o.lockPtr;
	cursor = o.cursor;
	start = o.start;
	batchStart = o.batchStart;
	stride = o.stride;
	discard = o.discard;
	locked = o.locked;
	return *this;
}

#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
