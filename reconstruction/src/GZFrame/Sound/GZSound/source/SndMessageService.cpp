// flags: o1
// cGZSndMgr (director 0xE9D3A40B, constructor 0x00969AF1, 0xA8 bytes): a
// system service (0x1AF85BFB) that dispatches sound messages: it keeps
// target lists per message id, handler and sink lists and a table of
// registered objects. The class name is from the Mac build, the others are inferred. Interfaces: the service (+0), a
// 32-slot dispatcher interface (+0x1C, vtable 0x00AD7300) and a 4-slot tick
// target (+0x20, vtable 0x00AD72F0).
#include <list>
#include <map>
#include <new>
#include "cRZUnknown.h"
#include "cRZCriticalSection.h"
#include "cIGZSystemService.h"
#include "cRZSystemService.h"
#include "cI5B34F0AF.h"
#include "cLockHolder.h"
#include "HashIterA.h"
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

class cIColorSrc : public cIGZUnknown
{
public:
	virtual void U3() = 0;
	virtual void U4() = 0;
	virtual uint32_t GetColor() = 0;
};

uint32_t ConvertColor(uint32_t value, bool flag);   // 0x00932F76

class cITickEntry : public cIGZUnknown
{
public:
	virtual void U3() = 0;
	virtual void U4() = 0;
	virtual void U5() = 0;
	virtual void U6() = 0;
	virtual bool Poll() = 0;   // +0x1C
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

#pragma code_seg(".text$00968A9D")
bool cGZSndMgr::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x3AF85BB7)
	{
		if (!outPtr)
			return false;
		*outPtr = static_cast<cIDisp *>(this);
		AddRef();
		return true;
	}
	return cRZSystemService::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00968AD1")
uint32_t cGZSndMgr::Release()
{
	if (refCount == 1)
		Shutdown();
	return cRZSystemService::Release();
}

#pragma code_seg(".text$00968B1D")
bool cGZSndMgr::SndAutoPlay(uint32_t a)
{
	return SndAutoPlay(a, limit);
}

#pragma code_seg(".text$00968B2C")
bool cGZSndMgr::S21(uint32_t a)
{
	return SystemSndAutoPlay(a, limit);
}

#pragma code_seg(".text$00968B67")
bool cGZSndMgr::SetDefaultSndDataSourcePlayer2DClassId(uint32_t v)
{
	valA = v;
	return true;
}

#pragma code_seg(".text$00968B76")
bool cGZSndMgr::GetDefaultSndDataSourcePlayer2DClassId(uint32_t *v)
{
	*v = valA;
	return true;
}

#pragma code_seg(".text$00968B87")
bool cGZSndMgr::SetDefaultSndDataSourcePlayer3DClassId(uint32_t v)
{
	valB = v;
	return true;
}

#pragma code_seg(".text$00968B96")
bool cGZSndMgr::GetDefaultSndDataSourcePlayer3DClassId(uint32_t *v)
{
	*v = valB;
	return true;
}

#pragma code_seg(".text$00968C18")
bool cGZSndMgr::GetResource(uint32_t a, uint32_t b, uint32_t c)
{
	cISndTarget *t = res.p;
	if (t)
		return t->Forward(a, b, c, 0, 0);
	return false;
}

#pragma code_seg(".text$00968D08")
bool cGZSndMgr::RemoveSndCreator(cIGZUnknown *obj)
{
	bool found = false;
	cLockHolder holder(*lock);
	cnt1++;
	tListA::iterator it = list1.begin();
	tListA::iterator end = list1.end();
	goto test;
body:
	if (it->p == obj)
	{
		list1.erase(it);
		found = true;
		goto done;
	}
	++it;
test:
	if (it != end)
		goto body;
done:
	cnt1--;
	return found;
}

#pragma code_seg(".text$00968F11")
void cGZSndMgr::Tick(uint32_t unused)
{
	cLockHolder holder(*lock);
	if (!list2.empty())
	{
		if (!static_cast<cITickEntry *>(list2.front().p)->Poll())
			list2.pop_front();
	}
}

#pragma code_seg(".text$009692FC")
void *cGZSndMgr::SystemSndID(uint32_t key)
{
	cLockHolder holder(*lock);
	HashNode *n = hashB.Find(key);
	return n ? n->value : 0;
}

#pragma code_seg(".text$00969475")
bool cGZSndMgr::AddSndToAutoPlayList(cIGZUnknown *obj)
{
	list2.push_back(cRefB<cIGZUnknown>(obj));
	return true;
}

#pragma code_seg(".text$00969536")
bool cGZSndMgr::SystemSndAutoPlay(int a, uint32_t b)
{
	cIGZUnknown *obj = 0;
	bool have;
	{
		cLockHolder holder(*lock);
		HashNode *n = hashB.Find(a);
		have = n != 0;
		if (have)
			obj = (cIGZUnknown *)n->value;
	}
	if (have)
		return SndAutoPlay((uint32_t)obj, b);
	return SndAutoPlay(0, b);
}

#pragma code_seg(".text$0096995C")
void cGZSndMgr::SetSystemSndID(uint32_t key, void *value)
{
	cLockHolder holder(*lock);
	HashNode *n = hashB.Find(key);
	if (n)
		hashB.Erase(HashIterA(n, (HashTblA *)&hashB));
	struct { uint32_t k; void *v; } pair;
	pair.k = key;
	pair.v = value;
	uint8_t ret[0xC];
	hashB.Insert(ret, &pair);
}

#pragma code_seg(".text$00969710")
void cGZSndMgr::S13(uint32_t key)
{
	cLockHolder holder(*lock);
	HashNode *n = hashA.Find(key);
	if (n)
		hashA.Erase(HashIterA(n, &hashA));
}

#pragma code_seg(".text$00969752")
void cGZSndMgr::S14(cIGZUnknown *obj)
{
	cLockHolder holder(*lock);
	cntA++;
	HashIterA it;
	hashA.Begin(&it);
	for (; it.node; it.Increment())
	{
		if (it.node->value == obj)
		{
			hashA.Erase(it);
			break;
		}
	}
	cntA--;
}

#pragma code_seg(".text$00968AE7")
bool cGZSndMgr::GetSound(cIGZUnknown *a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	uint32_t col = ConvertColor(static_cast<cIColorSrc *>(a)->GetColor(), false);
	return S18(col | 0xFF000000, b, c, d, e);
}

#pragma code_seg(".text$009693C0")
bool cGZSndMgr::S18(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	bool r = false;
	if (!svc.p->NumRenderers())
		return false;
	{
		cLockHolder holder(*lock);
		HashNode *n = hashA.Find(a);
		if (n)
		{
			cICallback *cb = (cICallback *)n->value;
			if (!cb)
				r = false;
			else
				r = cb->Call(d, e);
			return r;
		}
	}
	{
		cLockHolder holder(*lock);
		cnt1++;
		for (tListA::iterator it = list1.begin(); it != list1.end(); ++it)
		{
			r = static_cast<cISndTarget *>(it->p)->Forward(a, b, c, d, e);
			if (r)
				break;
		}
		cnt1--;
	}
	return r;
}

#pragma code_seg(".text$00968F4F")
bool cGZSndMgr::S27(uint32_t x)
{
	bool found = false;
	cLockHolder holder(*lock);
	cnt3++;
	TNode *hdr = map3.header;
	for (TNode *n = hdr->left; n != hdr; n = TreeInc(n))
	{
		if ((uint32_t)n->value == x)
		{
			((Tree *)&map3)->Erase(TIter(n));
			found = true;
			break;
		}
	}
	cnt3--;
	return found;
}

#pragma code_seg(".text$00968FB0")
bool cGZSndMgr::S26(uint32_t a)
{
	bool r = false;
	cLockHolder holder(*lock);
	cnt3++;
	TNode *n = ((Tree *)&map3)->Find(a);
	if (n != map3.header)
	{
		r++;
		((Tree *)&map3)->Erase(TIter(n));
	}
	cnt3--;
	return r;
}

#pragma code_seg(".text$00968FFE")
bool cGZSndMgr::GetSndDataSourceCreator(uint32_t a, uint32_t b, uint32_t c)
{
	cLockHolder holder(*lock);
	cnt3++;
	int saved = cnt3;
	TNode *n = ((Tree *)&map3)->Find(a);
	saved--;
	bool r;
	cnt3 = saved;
	if (n == map3.header)
		r = false;
	else
		r = ((cICallback *)n->value)->Call(b, c);
	return r;
}

#pragma code_seg(".text$0096958D")
void cGZSndMgr::S30(uint32_t a)
{
	cLockHolder holder(*lock);
	TNode *n = map4.Find(a);
	if (n != map4.header)
		map4.Erase(TIter(n));
}

#pragma code_seg(".text$009695CB")
void cGZSndMgr::S31(uint32_t x)
{
	cLockHolder holder(*lock);
	cnt4++;
	TNode *hdr = map4.header;
	for (TNode *n = hdr->left; n != hdr; n = TreeInc(n))
	{
		if ((uint32_t)n->value == x)
		{
			map4.Erase(TIter(n));
			break;
		}
	}
	cnt4--;
}

#pragma code_seg()
