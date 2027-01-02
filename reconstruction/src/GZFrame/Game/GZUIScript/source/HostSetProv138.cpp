// flags: o1
// Small accessors of the classes around 0x0094C300-0x0094C4B0 (class names
// inferred; in the Mac builds they are parts of cGZLegacyControl, from which the
// method names are taken where known).
#include "gzcom.h"

template <int N> struct Idx {};
template <class B, int N> struct FillB : FillB<B, N - 1> { virtual void f(Idx<N>) = 0; };
template <class B> struct FillB<B, 0> : B {};
#define SLOTU(name, off, ret, args) struct name : FillB<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };

class cIGZNameService;

struct cHost
{
	char unknown_0x00[0x8];
	cIGZUnknown *r8;
	cIGZUnknown *rC;
	cIGZUnknown *r10;
	cIGZUnknown *r14;
	uint32_t pad18;
	bool flag1c;
	cIGZNameService *GetControlVocabulary();   // 0x0094C30E
	void SetOwnControl(bool v);           // 0x0094C314
	bool SetParent(cIGZUnknown *p);       // 0x0094C31E
	void UseWinProc(cIGZUnknown *p);      // 0x0094C375
	void ForceControl(cIGZUnknown *p);    // 0x0094C3A1
};
struct cIProv : public cIGZUnknown { virtual cIGZUnknown *Get() = 0; };   // slot 3
__forceinline void **ZeroOut(cIGZUnknown **pp) { *pp = 0; return (void **)pp; }

SLOTU(cIFwd63, 0xfc, uint32_t, ())
SLOTU(cIFwd64, 0x100, void, (uint32_t))
SLOTU(cIFwd54, 0xd8, void, (uint32_t))
SLOTU(cIFwd47, 0xbc, void, (uint32_t))
struct cForward
{
	char unknown_0x00[0xc];
	cIGZUnknown *rC;
	cIGZUnknown *r10;
	uint32_t GetID();           // 0x0094C3CD
	void SetID(uint32_t a);     // 0x0094C3E1
	bool Fwd54(uint32_t a);     // 0x0094C3F5
	bool Fwd47(uint32_t a);     // 0x0094C413
};

// NEAR MISS: SetParent 0x0094C31E: the original loads the vtable pointer of the interface before it clears
// the parameter slot reused as the QueryInterface output; here the clear comes first.
#pragma code_seg(".text$0094C31E")
bool cHost::SetParent(cIGZUnknown *p)
{
	if (r14)
	{
		r14->Release();
		r14 = 0;
	}
	if (p)
	{
		cIProv *h = 0;
		if (p->QueryInterface(0x9a4527cb, (void **)&h))
		{
			r14 = h->Get();
			if (r14)
				r14->AddRef();
			h->Release();
		}
	}
	return true;
}
#pragma code_seg()
