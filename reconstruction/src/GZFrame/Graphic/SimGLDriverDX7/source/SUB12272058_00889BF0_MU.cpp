// Device state of the Direct3D 7 driver: draws and clears the queued primitives.
#pragma optimize("a", on)   // must come before the types; some neighbouring functions match only without it
#include <vector>
#include "cRZRefCount.h"
#include "cIDevState.h"

namespace nSGLDX7
{

class IDDraw7_00889BF0;
class ID3D7_00889BF0;
class ID3DDev7_00889BF0 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0;
	virtual long __stdcall DrawPrimitiveVB(uint32_t type, void *vb, uint32_t start, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitiveVB(uint32_t type, void *vb, uint32_t start, uint32_t count, uint16_t *idx, uint32_t idxCount, uint32_t flags) = 0;
};

class cSurfPtr_00889BF0   // reference-counted interface pointer
{
public:
	cIGZUnknown *p;
};

struct sTexEntry_00889BF0   // one vertex buffer, 0x30 bytes
{
	sTexEntry_00889BF0(const sTexEntry_00889BF0 &o);               // 0x008895B0
	sTexEntry_00889BF0 &operator=(const sTexEntry_00889BF0 &o);    // 0x00889620
	IDDraw7_00889BF0 *dd;           // +0x00
	ID3D7_00889BF0 *d3d;            // +0x04
	cSurfPtr_00889BF0 vb;           // +0x08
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

struct sDraw_00889BF0
{
	uint32_t prim, start, count;
	uint16_t *idx;
	uint32_t idxCount;
};

class cDrawList_00889BF0 : public std::vector<sDraw_00889BF0>
{
public:
	void ClearAll();   // 0x00889B00
};

class cDrvView_00889BF0;

class cPrimitiveManager_00889BF0 : public cIDevState, public cRZRefCount
{
public:
	cPrimitiveManager_00889BF0();                                         // 0x00889D80
	virtual ~cPrimitiveManager_00889BF0();                                // deleting destructor 0x0088A140
	virtual bool QueryInterface(uint32_t iid, void **out);     // 0x00889220
	virtual uint32_t AddRef() { return cRZRefCount::AddRef(); }
	virtual uint32_t Release() { return cRZRefCount::Release(); }
	virtual uint32_t V3(uint32_t) { return 0; }
	virtual uint32_t GetField10(uint32_t index);         // 0x00889780
	virtual uint32_t GetField0C(uint32_t index);         // 0x008897A0
	virtual void *Lock(uint32_t index, uint32_t count);   // 0x0088A1F0
	virtual void *Alloc(uint32_t index, uint32_t count); // 0x008897C0
	virtual void ReleaseVertices(uint32_t index);        // 0x00889AC0
	virtual void DrawPrims(uint32_t index, uint32_t prim);   // 0x00889820
	virtual void DrawPrimsIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx);   // 0x00889870
	virtual void RecreateAll();                          // 0x008898D0
	long FlushInternal();                                // 0x00889BF0
private:
	cDrvView_00889BF0 *owner;                  // +0x0C
	ID3D7_00889BF0 *d3d;                       // +0x10
	ID3DDev7_00889BF0 *dev;                    // +0x14
	cDrawList_00889BF0 draws;         // +0x18
	std::vector<uint16_t> indices;    // +0x24
	uint32_t indexUsed;               // +0x30
	std::vector<sTexEntry_00889BF0> buffers;   // +0x34
};

#pragma code_seg(".text$00889BF0")
long cPrimitiveManager_00889BF0::FlushInternal()
{
	long hr = 0;
	if (!draws.empty())
	{
		if (!d3d)
			return 0x80004005;
		sDraw_00889BF0 *it = draws.begin();
		sDraw_00889BF0 *end = draws.end();
		sTexEntry_00889BF0 *buffer = buffers.begin();
		if (it != end)
		{
			ID3DDev7_00889BF0 *d = dev;
			do
			{
				long r;
				if (it->idx)
					r = d->DrawIndexedPrimitiveVB(it->prim, buffer->vb.p, it->start, it->count, it->idx, it->idxCount, 0);
				else
					r = d->DrawPrimitiveVB(it->prim, buffer->vb.p, it->start, it->count, 0);
				hr = r;
			} while (++it != end);
		}
		draws.ClearAll();
	}
	return hr;
}
#pragma code_seg()
}
