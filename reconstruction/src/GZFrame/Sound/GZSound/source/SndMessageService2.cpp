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
#include "HashIterA.h"
#include "cI5B34F0AF.h"
#include "cLockHolder.h"
#include "cRZSystemService.h"
#include "cGZSndMgr.h"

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


class cICallback
{
public:
	virtual bool Call(uint32_t a, uint32_t b) = 0;
};

struct TNode
{
	void *p0;
	void *p1;
	TNode *left;
	void *p3;
	uint32_t key;
	void *value;
};

TNode *TreeInc(TNode *n);   // 0x0040D4C0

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
struct PairB
{
	__forceinline PairB(uint32_t k, const cRefC<cIGZUnknown> &v) : key(k), value(v) {}
	uint32_t key;
	cRefC<cIGZUnknown> value;
};

struct cListAPush
{
	void PushBack(const cRefA<cIGZUnknown> &v);   // 0x009690F4 (the original has its own copy of push_back)
};

#pragma code_seg(".text$00969335")
bool cGZSndMgr::RegisterSndCreator(cIGZUnknown *obj)
{
	cIGZUnknown *tmp;
	bool ok = false;
	if (obj)
	{
		tmp = 0;
		ok = obj->QueryInterface(0x3AF9866F, (void **)&tmp);
		if (!ok)
		{
			if (tmp)
				tmp->Release();
		}
	}
	if (!ok)
		return false;
	RemoveSndCreator(obj);
	{
		cLockHolder holder(*lock);
		cnt1++;
		((cListAPush *)&list1)->PushBack(cRefA<cIGZUnknown>(obj));
		cnt1--;
	}
	if (tmp)
		tmp->Release();
	return true;
}

#pragma code_seg(".text$00969055")
bool cGZSndMgr::GetSndDataSource(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	bool r = false;
	{
		cLockHolder holder(*lock);
		TNode *n = map4.Find(a);
		if (n != map4.header)
		{
			cICallback *cb = (cICallback *)n->value;
			if (cb)
				r = cb->Call(d, e);
			return r;
		}
	}
	{
		cLockHolder holder(*lock);
		cnt3++;
		for (TNode *t = map3.header->left; t != map3.header; t = TreeInc(t))
		{
			r = ((cISndTarget *)t->value)->Forward(a, b, c, d, e);
			if (r)
				break;
		}
		cnt3--;
	}
	return r;
}

#pragma code_seg(".text$00969A31")
bool cGZSndMgr::RegisterSndDataSourceCreator(cIGZUnknown *obj, uint32_t key)
{
	bool ok = false;
	void *tmp;
	if (obj)
	{
		tmp = 0;
		ok = obj->QueryInterface(0x9B75709E, &tmp);
	}
	if (!ok)
		return false;
	((cIGZUnknown *)tmp)->Release();
	S26(key);
	cLockHolder holder(*lock);
	cnt3++;
	map3.Index(key).Assign(cRefA<cIGZUnknown>(obj));
	cnt3--;
	return true;
}

#pragma code_seg(".text$009697B7")
void cGZSndMgr::RegisterSndDataSource(cIGZUnknown *obj, uint32_t key)
{
	cLockHolder holder(*lock);
	if (map4.Find(key) == map4.header)
	{
		cRefA<cIGZUnknown> r(obj);
		PairB p(key, (const cRefC<cIGZUnknown> &)r);
		uint8_t ret[8];
		map4.Insert(ret, &p);
	}
}

#pragma code_seg(".text$00969AF1")
cGZSndMgr::cGZSndMgr() : cRZSystemService(0x1AF85BFB, 0x7A11E), inited(false), limit(0x400), cntA(0), lock(0), cnt1(0), cnt2(0), cnt3(0), cnt4(0), valA(0), valB(0)
{
	lock = new cRZCriticalSection;
}

#pragma code_seg(".text$00969889")
cGZSndMgr::~cGZSndMgr()
{
	Shutdown();
	delete lock;
	lock = 0;
}

#pragma code_seg()
