// flags: o1
// cClassFA3562FB (class ID 0xFA3562FB, constructor 0x0094B400, 0x60 bytes;
// cGZUIScriptService in the Mac editions): a framework object with five small interfaces (+0 .. +0x10)
// and a cRZSystemService base (+0x14). It binds to a DOM-like object (class
// 0xBA2E7953) and keeps a queue of targets. The methods of the interfaces have their
// original names, except Call, GetRef5C and S5; the rest is inferred.
#include <string>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZString.h"
#include "cIGZSystemService.h"
#include "cIFA0.h"
#include "cIFA1.h"
#include "cIFA2.h"
#include "cIFA3.h"
#include "cIFA4.h"
#include "cRZSystemService.h"

template <int N> struct Idx {};
template <class B, int N> struct FillB : FillB<B, N - 1> { virtual void f(Idx<N>) = 0; };
template <class B> struct FillB<B, 0> : B {};

struct cICOMLib : public cIGZUnknown
{
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **out);
};
cICOMLib *GZCOM();   // 0x0090DDF1

struct cKey3 { uint32_t a; uint32_t b; uint32_t c; cKey3() {} cKey3(const cKey3 &k) : a(k.a), b(k.b), c(k.c) {} };
struct cPropEntry { uint32_t id; void *value; };
struct cPropBag { cPropEntry *begin; cPropEntry *end; };

// the object bound at +0x34 (class 0xBA2E7953, interface 0x5A2C1570)
struct cIDom : public cIGZUnknown
{
	virtual void SetOwner(cIFA2 *owner) = 0;   // slot 3
	virtual void s4() = 0;
	virtual void s5() = 0;
	virtual void Do6(uint32_t a) = 0;
	virtual void Do7(uint32_t a) = 0;
	virtual void Do8(uint32_t a) = 0;
	virtual void SetName(const cRZString &name, uint32_t index) = 0;   // slot 9
};
struct cIVal : public cIGZUnknown
{
	virtual cIGZUnknown *Get() = 0;      // slot 3
	virtual void s4() = 0;
	virtual void Set(uint32_t v) = 0;    // slot 5
	virtual void Set2(uint32_t v) = 0;   // slot 6
};
// an item (slot 5 gives a child, slot 9 a flag)
struct cIItem : public cIGZUnknown
{
	virtual void s3() = 0;
	virtual cIGZUnknown *Get4() = 0;
	virtual cIGZUnknown *Child(uint32_t a) = 0;   // slot 5
	virtual void s6() = 0;
	virtual void s7() = 0;
	virtual void s8() = 0;
	virtual void Flag(uint32_t v) = 0;   // slot 9
};

struct cTargetList
{
	struct LNode { LNode *next; LNode *prev; cIGZUnknown *value; };
	struct tAlloc { tAlloc() {} };
	LNode *head;
	cTargetList(const tAlloc &a);              // 0x0093F7EB
	~cTargetList();                            // 0x0096EDBC
	bool empty() const { return head->next == head; }
	cIGZUnknown *front() const { return head->next->value; }
	void pop_front();                          // 0x009D6185
	void remove(cIGZUnknown *const &p);        // 0x009D74D9
};

class cClassFA3562FB : public cIFA0, public cIFA1, public cIFA2, public cIFA3, public cIFA4, public cRZSystemService
{
public:
	cClassFA3562FB();   // 0x0094B400
	virtual ~cClassFA3562FB();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0094B120
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Init();       // 0x0094B07E
	virtual bool Shutdown();   // 0x0094B5F4

	// cIFA0
	virtual bool Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);   // 0x0094B08B
	virtual cIGZUnknown *CreateWindowFromScript(const cKey3 *key, uint32_t x, uint32_t y);   // 0x0094B210
	virtual cIGZUnknown *ExecuteScriptString(const cKey3 *k);   // 0x0094BA22
	virtual cIGZUnknown *ExecuteScriptFile(const cKey3 *k);   // 0x0094BA51
	virtual cIGZUnknown *ExecuteScriptResource(const cKey3 *k);   // 0x0094BA80
	virtual cIDom *GetScriptInterpreter();     // 0x0094BAAF
	virtual cIGZUnknown *GetRef5C();           // 0x009D41AD
	virtual void SetResourceFactory(cIGZUnknown *p);   // 0x0094B0C7
	// cIFA1
	virtual bool SetLegacyParent(uint32_t arg);   // 0x0094B676
	virtual bool SetLegacyWinProc(cIGZUnknown *p);   // 0x0094B0F3
	// cIFA2
	virtual bool ScriptBegin(cIGZUnknown *p);             // 0x0094B19D
	virtual bool ScriptEnd(cIGZUnknown *p, bool flag);    // 0x0094B55D
	virtual bool S5(uint32_t a, uint32_t b);              // 0x0092B33A
	// cIFA3
	virtual bool BeginExecuteTag(cIGZUnknown *p, uint32_t clsid);   // 0x0094B364
	virtual bool EndExecuteTag(cIGZUnknown *p, void *unused);   // 0x0094B1F4
	virtual bool S5(uint32_t a, uint32_t b, uint32_t c);  // 0x0092973B
	// cIFA4
	virtual bool ScriptTag(cIGZUnknown *target, uint32_t op, cPropBag *bag);   // 0x0094BABC

	bool EnsureDom();          // 0x0094B73A
	cIGZUnknown *Front();      // 0x0094B354
	bool PopTarget();          // 0x0094B53A
	bool ReleasePending();     // 0x0094B653

	bool active;               // +0x30
	cIDom *dom;                // +0x34
	cIGZUnknown *obj38;        // +0x38
	bool flag3c;               // +0x3C
	cTargetList targets;       // +0x40
	cIGZUnknown *pending;      // +0x44
	bool flag48;               // +0x48
	uint32_t id4c;             // +0x4C
	cIGZUnknown *r50;          // +0x50
	cIGZUnknown *r54;          // +0x54
	cIGZUnknown *r58;          // +0x58
	cIGZUnknown *r5c;          // +0x5C
};

#define SLOTU(name, off, ret, args) struct name : FillB<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };
SLOTU(cIAttach, 0x34, void, (void *))
SLOTU(cIDetach, 0x38, void, ())
struct cIRun
{
	virtual bool Run(uint32_t d, uint32_t e) = 0;   // slot 0
	virtual void s1() = 0;
	virtual void Release() = 0;
};

#pragma code_seg(".text$0094B07E")
bool cClassFA3562FB::Init()
{
	if (!active)
		active = true;
	return true;
}
#pragma code_seg(".text$0094B08B")
bool cClassFA3562FB::Call(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
	bool r = false;
	cIRun *o = (cIRun *)CreateWindowFromScript((const cKey3 *)a, b, c);
	if (o)
	{
		if (o->Run(d, e))
			r = true;
		o->Release();
	}
	return r;
}
#pragma code_seg(".text$0094B0C7")
void cClassFA3562FB::SetResourceFactory(cIGZUnknown *p)
{
	if (p != r5c)
	{
		if (p)
			p->AddRef();
		if (r5c)
			r5c->Release();
		r5c = p;
	}
}
#pragma code_seg(".text$0094B0F3")
bool cClassFA3562FB::SetLegacyWinProc(cIGZUnknown *p)
{
	cIGZUnknown *old = r58;
	if (p != old)
	{
		if (old)
			old->Release();
		r58 = p;
		if (p)
			p->AddRef();
	}
	return true;
}
#pragma code_seg(".text$0094B120")
bool cClassFA3562FB::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x1a2bdeb8:
		*outPtr = (cIFA2 *)this;
		AddRef();
		return true;
	case 0x1a2bdeb9:
		*outPtr = (cIFA3 *)this;
		AddRef();
		return true;
	case 0x1a2bdeba:
		*outPtr = (cIFA4 *)this;
		AddRef();
		return true;
	case 0x7a4a48ed:
		*outPtr = (cIFA1 *)this;
		AddRef();
		return true;
	case 1:
	case 0xfa3562fa:
		*outPtr = this;
		AddRef();
		return true;
	}
	return cRZSystemService::QueryInterface(iid, outPtr);
}
#pragma code_seg(".text$0094B18D")
uint32_t cClassFA3562FB::AddRef()
{
	return cRZSystemService::AddRef();
}
#pragma code_seg(".text$0094B195")
uint32_t cClassFA3562FB::Release()
{
	return cRZSystemService::Release();
}
#pragma code_seg(".text$0094B19D")
bool cClassFA3562FB::ScriptBegin(cIGZUnknown *p)
{
	if (!flag3c)
	{
		if (GZCOM()->GetClassObject(0xba2e7954, 0x1a2bdebb, (void **)&obj38))
			((cIAttach *)p)->m(obj38);
	}
	bool r = GZCOM()->GetClassObject(0x5a354595, 0x1a35608a, (void **)&r50) != 0;
	return r;
}
#pragma code_seg(".text$0094B1F4")
bool cClassFA3562FB::EndExecuteTag(cIGZUnknown *p, void *unused)
{
	if (flag48)
	{
		((cIDetach *)p)->m();
		flag48 = false;
	}
	return true;
}
#pragma code_seg(".text$0094B354")
cIGZUnknown *cClassFA3562FB::Front()
{
	if (!targets.empty())
		return targets.front();
	return 0;
}
#pragma code_seg(".text$0094B364")
bool cClassFA3562FB::BeginExecuteTag(cIGZUnknown *p, uint32_t clsid)
{
	id4c = clsid;
	if (r54)
	{
		r54->Release();
		r54 = 0;
	}
	if (GZCOM()->GetClassObject(clsid, 0x1a356083, (void **)&r54))
	{
		cIVal *v = 0;
		if (r54->QueryInterface(0x9a4527cb, (void **)&v))
		{
			v->Set2((uint32_t)r58);
			v->Release();
			v = 0;
		}
		((cIItem *)r54)->Flag((uint32_t)Front());
		pending = r54;
		((cIAttach *)p)->m(((cIItem *)r54)->Get4());
		flag48 = true;
		return true;
	}
	return false;
}
#pragma code_seg(".text$0094B53A")
bool cClassFA3562FB::PopTarget()
{
	if (!targets.empty())
	{
		targets.front()->Release();
		targets.pop_front();
		return true;
	}
	return false;
}
#pragma code_seg(".text$0094B55D")
bool cClassFA3562FB::ScriptEnd(cIGZUnknown *p, bool flag)
{
	if (!flag)
	{
		if (r50)
		{
			r50->Release();
			r50 = 0;
		}
		if (r54)
		{
			r54->Release();
			r54 = 0;
		}
		if (flag48)
		{
			((cIDetach *)p)->m();
			flag48 = false;
		}
		if (!flag3c)
		{
			((cIDetach *)p)->m();
			obj38->Release();
			obj38 = 0;
			while (PopTarget())
				;
			pending = 0;
		}
	}
	else if (!flag3c)
	{
		((cIDetach *)p)->m();
		obj38->Release();
		obj38 = 0;
		while (PopTarget())
			;
		pending = 0;
	}
	return true;
}
#pragma code_seg(".text$0094B5F4")
bool cClassFA3562FB::Shutdown()
{
	if (active)
	{
		if (dom)
		{
			dom->Release();
			dom = 0;
		}
		if (r50)
		{
			r50->Release();
			r50 = 0;
		}
		if (r54)
		{
			r54->Release();
			r54 = 0;
		}
		if (r5c)
		{
			r5c->Release();
			r5c = 0;
		}
		while (PopTarget())
			;
		active = false;
	}
	return true;
}
#pragma code_seg(".text$0094B653")
bool cClassFA3562FB::ReleasePending()
{
	if (pending)
	{
		pending->AddRef();
		targets.remove(pending);
		pending = 0;
	}
	return true;
}
#pragma code_seg(".text$0094B676")
bool cClassFA3562FB::SetLegacyParent(uint32_t arg)
{
	cIGZUnknown *o = 0;
	if (GZCOM()->GetClassObject(0xfa450242, 0x1a356083, (void **)&o))
	{
		cIVal *s = 0;
		if (o->QueryInterface(0x9a4527cb, (void **)&s))
		{
			s->Set(arg);
			s->Release();
			s = 0;
		}
		pending = o;
		ReleasePending();
		o->Release();
	}
	return true;
}
#pragma code_seg(".text$0094B6EC")
cClassFA3562FB::~cClassFA3562FB()
{
	Shutdown();
}
#pragma code_seg(".text$0094B400")
cClassFA3562FB::cClassFA3562FB()
	: cRZSystemService(0x5a356e15, 0xffd23940), active(false), dom(0), obj38(0), flag3c(false), targets(cTargetList::tAlloc()),
	  pending(0), flag48(false), id4c(0), r50(0), r54(0), r58(0), r5c(0)
{
}
#pragma code_seg(".text$0094B73A")
bool cClassFA3562FB::EnsureDom()
{
	if (!dom)
	{
		if (GZCOM()->GetClassObject(0xba2e7953, 0x5a2c1570, (void **)&dom))
		{
			dom->SetName(cRZString("_null"), 0);
			dom->SetName(cRZString("_children"), 1);
			dom->SetName(cRZString("_/children"), 2);
			dom->SetName(cRZString("_define"), 3);
			dom->SetName(cRZString("_name"), 4);
			dom->SetName(cRZString("_val"), 5);
			flag3c = true;
			dom->SetOwner((cIFA2 *)this);
			dom->SetName(cRZString("none"), 0);
			dom->SetName(cRZString("children"), 1);
			dom->SetName(cRZString("/children"), 2);
			dom->SetName(cRZString("define"), 3);
			dom->SetName(cRZString("name"), 4);
			dom->SetName(cRZString("val"), 5);
			dom->SetName(cRZString("LEGACY"), 0xfa450242);
			dom->SetName(cRZString("comic9"), 0x12);
			dom->SetName(cRZString("comic10"), 0x13);
			flag3c = false;
		}
	}
	return dom != 0;
}
#pragma code_seg(".text$0094BA22")
cIGZUnknown *cClassFA3562FB::ExecuteScriptString(const cKey3 *k)
{
	if (EnsureDom())
	{
		dom->SetOwner((cIFA2 *)this);
		dom->Do6((uint32_t)k);
	}
	cIGZUnknown *r = r50;
	r50 = 0;
	return r;
}
#pragma code_seg(".text$0094BA51")
cIGZUnknown *cClassFA3562FB::ExecuteScriptFile(const cKey3 *k)
{
	if (EnsureDom())
	{
		dom->SetOwner((cIFA2 *)this);
		dom->Do7((uint32_t)k);
	}
	cIGZUnknown *r = r50;
	r50 = 0;
	return r;
}
#pragma code_seg(".text$0094BA80")
cIGZUnknown *cClassFA3562FB::ExecuteScriptResource(const cKey3 *k)
{
	if (EnsureDom())
	{
		dom->SetOwner((cIFA2 *)this);
		dom->Do8((uint32_t)k);
	}
	cIGZUnknown *r = r50;
	r50 = 0;
	return r;
}
#pragma code_seg(".text$0094BAAF")
cIDom *cClassFA3562FB::GetScriptInterpreter()
{
	EnsureDom();
	return dom;
}
#pragma code_seg()
