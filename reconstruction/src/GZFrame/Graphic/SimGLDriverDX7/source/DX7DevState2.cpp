// The vertex buffer manager of the Direct3D 7 driver (nSGLDX7::cPrimitiveManager; class
// and member names inferred): a table of vertex buffers (0x30-byte entries), a
// list of queued draws and an index scratch buffer.
#include <vector>
#include "cRZRefCount.h"
#include "cIDevState.h"

namespace nRZSimGL { uint32_t StandardVFStride(int format); }   // 0x008D0370
namespace nSGLDX7
{

class IUnk7
{
public:
	virtual long __stdcall QueryInterface(const void *, void **) = 0;
	virtual uint32_t __stdcall AddRef() = 0;
	virtual uint32_t __stdcall Release() = 0;
};
class IDDraw7 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0;
    virtual long __stdcall TestCooperativeLevel() = 0; };
class ID3D7 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual long __stdcall CreateVertexBuffer(void *desc, IUnk7 **vb, uint32_t flags) = 0; };
class ID3DDev7a {  public:virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual long __stdcall GetCaps(void *caps) = 0; };
class ID3DDev7 { public:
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
class IVB7 {  public:virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0;
	virtual long __stdcall Lock(uint32_t flags, void **data, uint32_t *size) = 0;
	virtual long __stdcall Unlock() = 0;
};

class cSurfPtr
{
public:
	cSurfPtr() : p(0) {}
	cSurfPtr(const cSurfPtr &o) : p(o.p) { if (p) p->AddRef(); }
	~cSurfPtr() { if (p) p->Release(); }
	cSurfPtr &operator=(const cSurfPtr &o)
	{
		if (this != &o)
		{
			IUnk7 *old = p;
			if (o.p != old)
			{
				if (o.p)
					o.p->AddRef();
				p = o.p;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	void Reset()
	{
		if (p)
		{
			IUnk7 *t = p;
			p = 0;
			t->Release();
		}
	}
	IUnk7 *p;
};

struct sTexEntry
{
	sTexEntry() {}
	sTexEntry(const sTexEntry &o);               // 0x008895B0
	sTexEntry &operator=(const sTexEntry &o);    // 0x00889620
	sTexEntry(IDDraw7 *dd_, ID3D7 *d3d_, uint32_t fmt_, uint32_t caps_)
		: dd(dd_), d3d(d3d_), capacity(0), fmt(fmt_), caps(caps_), cursor(0), batchStart(0), discard(false), locked(false)
	{
		stride = nRZSimGL::StandardVFStride(fmt_);
	}
	long Create(int count);                      // 0x008896B0
	void *Lock(int count, bool disc);          // 0x008899B0
	void Unlock();                               // 0x00889A90
	__forceinline void UnlockInl();
	IDDraw7 *dd;           // +0x00
	ID3D7 *d3d;            // +0x04
	cSurfPtr vb;           // +0x08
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

struct sDraw
{
	uint32_t prim, start, count;
	uint16_t *idx;
	uint32_t idxCount;
};

class cDrawList : public std::vector<sDraw>
{
public:
	__declspec(noinline) void ClearAll();   // 0x00889B00
	void PushBack(const sDraw &x);          // 0x00889C90
	void Overflow(sDraw *pos, const sDraw &x, const char &ft, uint32_t n, bool atEnd);   // 0x00626330
};

class cDrvView { public: void FlushStages(); };    // 0x00885DD0
extern const uint32_t kPrimTable[];                // 0x00AC4D74
uint32_t GDVertexFormatNumElements(uint32_t format, uint32_t elementType);   // 0x008D04F0

class cPrimitiveManager : public cIDevState, public cRZRefCount
{
public:
	cPrimitiveManager();                                         // 0x00889D80
	virtual ~cPrimitiveManager();                                // deleting destructor 0x0088A140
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
	void SetDevices(cDrvView *owner, ID3D7 *d3d, ID3DDev7 *dev);   // 0x00889260
	long Update();                                       // 0x00889BF0
	long Prepare();                                      // 0x00889DE0
	void Release2();                                     // 0x00889B60
	void Reset();                                        // 0x0088A1A0
	void *IndexSpace(uint32_t count);                    // 0x0088A240
	void AddBuffer(IDDraw7 *dd, ID3D7 *d3d, uint32_t unused, ID3DDev7a *dev);   // 0x0088A2B0
private:
	cDrvView *owner;                  // +0x0C
	ID3D7 *d3d;                       // +0x10
	ID3DDev7 *dev;                    // +0x14
	cDrawList draws;         // +0x18
	std::vector<uint16_t> indices;    // +0x24
	uint32_t indexUsed;               // +0x30
	std::vector<sTexEntry> buffers;   // +0x34
};

#pragma code_seg(".text$008891C0")
uint32_t VertexFormatToFVF(uint32_t format)
{
	uint32_t r = 0;
	if (GDVertexFormatNumElements(format, 0) > 0)
		r = 2;
	if (GDVertexFormatNumElements(format, 5) > 0)
		r |= 0x40;
	uint32_t n = GDVertexFormatNumElements(format, 7);
	if (n >= 2)
		r |= 0x200;
	else if (n >= 1)
		r |= 0x100;
	return r;
}

#pragma code_seg(".text$00889220")
bool cPrimitiveManager::QueryInterface(uint32_t iid, void **out)
{
	switch (iid)
	{
	case 1:
		*out = this;
		cRZRefCount::AddRef();
		return true;
	case 0x9CD86F9:
		*out = this;
		cRZRefCount::AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$00889260")
void cPrimitiveManager::SetDevices(cDrvView *o, ID3D7 *d, ID3DDev7 *v)
{
	owner = o;
	d3d = d;
	dev = v;
	RecreateAll();
}

#pragma code_seg(".text$008897C0")
void *cPrimitiveManager::Alloc(uint32_t index, uint32_t count)
{
	if (!d3d)
		return 0;
	sTexEntry &e = buffers[index];
	if (e.locked && e.lockPtr && (int)count + e.cursor <= e.capacity)
	{
		e.start = e.cursor;
		void *r = (char *)e.lockPtr + e.stride * e.start;
		e.cursor += count;
		return r;
	}
	return 0;
}

#pragma code_seg(".text$00889820")
void cPrimitiveManager::DrawPrims(uint32_t index, uint32_t prim)
{
	if (d3d)
	{
		sTexEntry &e = buffers[index];
		owner->FlushStages();
		dev->DrawPrimitiveVB(kPrimTable[prim], e.vb.p, e.batchStart, e.cursor - e.batchStart, 0);
	}
}

#pragma code_seg(".text$00889870")
void cPrimitiveManager::DrawPrimsIndexed(uint32_t index, uint32_t prim, uint32_t idxCount, uint16_t *idx)
{
	if (d3d)
	{
		sTexEntry &e = buffers[index];
		owner->FlushStages();
		dev->DrawIndexedPrimitiveVB(kPrimTable[prim], e.vb.p, e.batchStart, e.cursor - e.batchStart, idx, idxCount, 0);
	}
}


#pragma code_seg(".text$00889A90")
__declspec(noinline) void sTexEntry::Unlock()
{
	if (locked)
	{
		if (((IVB7 *)vb.p)->Unlock() < 0)
			Create(capacity);
		locked = false;
		lockPtr = 0;
	}
}

__forceinline void sTexEntry::UnlockInl()
{
	if (locked)
	{
		if (((IVB7 *)vb.p)->Unlock() < 0)
			Create(capacity);
		locked = false;
		lockPtr = 0;
	}
}

#pragma code_seg(".text$00889AC0")
void cPrimitiveManager::ReleaseVertices(uint32_t index)
{
	buffers[index].UnlockInl();
}

#pragma code_seg(".text$00889B00")
void cDrawList::ClearAll()
{
	sDraw *last = _M_finish;
	sDraw *dst = _M_start;
	sDraw *src = last;
	int n = _M_finish - src;
	for (; n > 0; --n)
	{
		*dst = *src;
		++src;
		++dst;
	}
	_M_finish = dst;
}

#pragma code_seg(".text$00889B60")
void cPrimitiveManager::Release2()
{
	if (d3d)
	{
		owner = 0;
		d3d = 0;
		dev = 0;
		draws.ClearAll();
		for (uint32_t i = 0; i < buffers.size(); i++)
		{
			sTexEntry &e = buffers[i];
			e.capacity = 0;
			e.cursor = 0;
			e.lockPtr = 0;
			e.discard = false;
			e.vb.Reset();
		}
	}
}

#pragma code_seg(".text$00889C90")
void cDrawList::PushBack(const sDraw &x)
{
	if (_M_finish != _M_end_of_storage._M_data)
	{
		if (_M_finish)
			*_M_finish = x;
		++_M_finish;
	}
	else
	{
		char dummy;
		Overflow(_M_finish, x, dummy, 1, true);
	}
}

#pragma code_seg(".text$00889D80")
cPrimitiveManager::cPrimitiveManager() : owner(0), d3d(0), dev(0), indexUsed(0)
{
}

#pragma code_seg(".text$0088A1A0")
void cPrimitiveManager::Reset()
{
	Release2();
	indices.clear();
	buffers.clear();
}

__forceinline cPrimitiveManager::~cPrimitiveManager()
{
}

}
#pragma code_seg()
template class std::vector<nSGLDX7::sTexEntry>;
// @place 0088A140 ??_GcDevState@nSGLDX7@@UAEPAXI@Z
// @place 00889960 ??$__copy@PAUsTexEntry@nSGLDX7@@PAU12@H@_STL@@YAPAUsTexEntry@nSGLDX7@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
