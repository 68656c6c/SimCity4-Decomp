// flags: o1
// cGZSndMgr (director 0xE9D3A40B, constructor 0x00969AF1, 0xA8 bytes): a
// system service (0x1AF85BFB) that dispatches sound messages: it keeps
// target lists per message id, handler and sink lists and a table of
// registered objects. The class name is from the Mac build, the others are inferred. Interfaces: the service (+0), a
// 32-slot dispatcher interface (+0x1C, vtable 0x00AD7300) and a 4-slot tick
// target (+0x20, vtable 0x00AD72F0).
#include <list>
#include <new>
#include "cRZUnknown.h"
#include "cRZCriticalSection.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "HashIterA.h"
#include "cI5B34F0AF.h"
#include "cLockHolder.h"
#include "cGZSndMgr.h"

cISndService *GetSndSvc();   // 0x00913C9E

struct cResPtr
{
	cResPtr();    // 0x004496C0
	~cResPtr();   // 0x004495C0
	cISndTarget *p;
};

// a smart pointer with out-of-line constructors (0x004F20C0, copy 0x00966956)
template <class T> class cRefC
{
public:
	cRefC(T *q);               // 0x004F20C0
	cRefC(const cRefC &o);     // 0x00966956
	~cRefC()
	{
		if (p)
			p->Release();
	}
	T *p;
};

struct HashNode
{
	HashNode *next;
	uint32_t key;
	void *value;
};

struct HashTblA;

struct TNode
{
	void *p0;
	void *p1;
	TNode *left;
	void *p3;
	uint32_t key;
	void *value;
};

struct cRefD
{
	cRefD &Assign(const cRefA<cIGZUnknown> &o);   // 0x00969FEA
};

struct PairA
{
	__forceinline PairA(uint32_t k, const cRefC<cIGZUnknown> &v) : key(k), value(v) {}
	uint32_t key;
	cRefC<cIGZUnknown> value;
};
__forceinline const PairA *AddrOf(const PairA &p) { return &p; }

class cISndObjX : public cIGZUnknown
{
public:
	virtual void X3(); virtual void X4(); virtual void X5();
	virtual bool X6(uint32_t a, uint32_t b, uint32_t c);   // +0x18
};

#pragma code_seg(".text$00968BA7")
bool cGZSndMgr::Init()
{
	cLockHolder holder(*lock);
	if (!inited)
	{
		inited = true;
		svc.Assign(GetSndSvc());
		if (!svc.p)
			return false;
		svc.p->RegisterTarget(this, 0xFA);
		{
			cResPtr r;
			res.Assign(r.p);
		}
	}
	return true;
}

#pragma code_seg(".text$009699BA")
void cGZSndMgr::RegisterSnd(cIGZUnknown *obj, uint32_t key)
{
	cLockHolder holder(*lock);
	if (!hashA.Find(key))
	{
		new (&obj) cRefC<cIGZUnknown>((cIGZUnknown *)obj);
		cRefC<cIGZUnknown> &r = (cRefC<cIGZUnknown> &)obj;
		{
			PairA pair(key, r);
			uint8_t ret[0xC];
			hashA.Insert(ret, &pair);
		}
		if (r.p)
			r.p->Release();
	}
}

#pragma code_seg(".text$009694A2")
bool cGZSndMgr::SndAutoPlay(uint32_t a, uint32_t b)
{
	cIGZUnknown *obj = 0;
	{
		cLockHolder holder(*lock);
		cntA++;
		int saved = cntA;
		HashNode *n = hashA.Find(a);
		saved--;
		cntA = saved;
		if (n)
		{
			obj = (cIGZUnknown *)n->value;
			obj->AddRef();
		}
		else if (!S18(a, 0, 0, 0x206077D2, (uint32_t)&obj))
			return false;
		AddSndToAutoPlayList(obj);
	}
	obj->Release();
	return ((cISndObjX *)obj)->X6(b, 0, 1);
}

#pragma code_seg()
