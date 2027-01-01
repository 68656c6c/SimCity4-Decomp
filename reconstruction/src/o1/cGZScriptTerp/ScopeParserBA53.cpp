// flags: o1
// cClassBA2E7953 (name not known; class ID 0xBA2E7953, constructor
// 0x00945404, vtable 0x00AD4718): a parser/builder for nested variable
// scopes. It keeps a stack of scope objects (cClassBA2E7954, vtable
// 0x00AD4764) and a pending value (flag +0x38, number +0x3C, variable object
// +0x40) plus a list of collected (number, variable) pairs at +0x44. Source
// views at +8/+0xC/+0x10, a target at +0x20 and the text buffer at +0x28. In
// the Mac builds it is cGZScriptTerp, from which the method names are taken where known; the others are inferred.
#include <string.h>
#include <string>
#include "gzcom.h"
#include <new>
#include "cRZString.h"

template <int N> struct Idx {};
template <class B, int N> struct FillB : FillB<B, N - 1> { virtual void f(Idx<N>) = 0; };
template <class B> struct FillB<B, 0> : B {};

#define SLOTU(name, off, ret, args) struct name : FillB<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };

// the resource service pointer (cResPtr48: constructor 0x004496C0, destructor 0x004495C0)
struct cIResSvc : public FillB<cIGZUnknown, 0x94 / 4 - 3>
{
	virtual bool GetResource(uint32_t id, cIGZUnknown **out, uint32_t flag) = 0;   // slot 37
	virtual void ReleaseResource(uint32_t id, cIGZUnknown **res) = 0;               // slot 38
};
struct cResPtr48
{
	cIResSvc *p;
	cResPtr48();
	~cResPtr48();
	cIResSvc *operator->() const { return p; }
};
// a readable resource (interface 0xC56B8F08)
struct cIResData : public FillB<cIGZUnknown, 0x6c / 4 - 3>
{
	virtual bool Read(void *buf, uint32_t n) = 0;   // slot 27
	virtual void pad28() = 0; virtual void pad29() = 0; virtual void pad30() = 0; virtual void pad31() = 0;
	virtual void pad32() = 0; virtual void pad33() = 0; virtual void pad34() = 0; virtual void pad35() = 0;
	virtual void pad36() = 0; virtual void pad37() = 0; virtual void pad38() = 0; virtual void pad39() = 0;
	virtual void pad40() = 0; virtual void pad41() = 0; virtual void pad42() = 0; virtual void pad43() = 0;
	virtual void pad44() = 0; virtual void pad45() = 0; virtual void pad46() = 0; virtual void pad47() = 0;
	virtual void pad48() = 0; virtual void pad49() = 0; virtual void pad50() = 0; virtual void pad51() = 0;
	virtual uint32_t Size() = 0;                    // slot 52
};
// a name string (the cIGZString slots used here)
struct cIName : FillB<cIGZUnknown, 0x18 / 4 - 3> { virtual const char *Data() const = 0; };

// stand-in for cRZFile (0x80 bytes); its methods are called directly
struct cRZFileLocal
{
	char body[0x80];
	cRZFileLocal(const cIName *path);   // 0x00918C00
	~cRZFileLocal();                    // 0x00918C70
	bool Exists();                      // 0x0091AB92
	bool Open(uint32_t access, uint32_t create, uint32_t share);   // 0x00919B00
	int32_t Length();                   // 0x009186F5
	bool ReadWithCount(void *data, uint32_t &count);   // 0x009192A9
};
// a scope object on the stack (class 0xBA2E7954)
struct cIScope : public cIGZUnknown
{
	virtual void S3();
	virtual bool S4(uint32_t key, cIGZUnknown *var);
	virtual bool S5();
	virtual bool Lookup(const cIName *name, cIGZUnknown **out);
	virtual bool S7();
};
// a variable object
struct cIVarBase : public cIGZUnknown { virtual uint32_t GetType() = 0; };
struct cIVarVal : FillB<cIVarBase, 0x124 / 4 - 4> { virtual uint32_t *Ptr() = 0; };
struct cIListenerE : public cIGZUnknown
{
	virtual void OnNumberBegin(void *src, uint32_t value);   // slot 3
	virtual void OnNumber(void *src, uint32_t value);        // slot 4
	virtual void OnValue(void *src, uint32_t number, cIGZUnknown *var);   // slot 5
};
struct cISourceG : public cIGZUnknown
{
	virtual void Begin(void *self);                          // slot 3
	virtual void End(void *self, uint32_t flag);             // slot 4
	virtual void Token(void *self, uint32_t arg);            // slot 5
};
struct cIViewF : public cIGZUnknown
{
	virtual void Pairs(void *self, uint32_t value, void *pairs);   // slot 3
};

struct cVarUIntRaw { cVarUIntRaw(uint32_t v); char unknown_0x00[0x14]; };   // 0x00915D6D
struct cVarStrRaw { cVarStrRaw(const cIName *s); char unknown_0x00[0x14]; };   // 0x00915CDE
struct cScope54 { cScope54(); char unknown_0x00[0x14]; };   // 0x009453D4

struct cScopeVec
{
	cIScope **start; cIScope **finish; cIScope **endOfStorage;
	cScopeVec() : start(0), finish(0), endOfStorage(0) {}
	uint32_t size() const { return finish - start; }
	cIScope *back() { return *(finish - 1); }
	cIScope *&at(uint32_t i) { return start[i]; }
	void pop_back() { --finish; }
	void PushBack(cIScope *const &p);           // 0x008FF785
	cIScope **Erase(cIScope **a, cIScope **b);   // 0x009A1ADD
};
struct cPair { uint32_t num; cIGZUnknown *var; };
// a vector of pairs with a custom allocator (+0x10)
struct cChildVector
{
	cPair *start; cPair *finish; cPair *endOfStorage; uint32_t pad0C; void *alloc; uint32_t pad14;
	cChildVector();                  // 0x00944A77
	void Destroy();                  // 0x009446E4
	void PushBack(const cPair &p);   // 0x00944A48
	void EraseRange(cPair *first, cPair *last);   // 0x00944B4E
	int size() const { return finish - start; }
};
extern "C" int __cdecl isdigit(int c);
uint32_t RZStringToULong(const char *s);   // 0x0090FE93
void RZSTLFree(void *p);                   // 0x0090CF63
struct cVarRaw { cVarRaw(); char unknown_0x00[0x14]; };   // 0x009166D4
SLOTU(cIVarSet, 0xe0, void, (uint32_t))

class cClassBA2E7953
{
public:
	cClassBA2E7953();
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x00944650
	virtual uint32_t AddRef();                                // 0x00968B60 (shared)
	virtual uint32_t Release();                               // 0x008D29B9 (shared)
	virtual bool SetScriptTarget(cIGZUnknown *obj);           // 0x0094451C
	virtual bool SetContext(cIGZUnknown *p);                  // 0x00944589
	virtual bool S5(uint32_t v);                              // 0x009D8564 (shared)
	virtual bool ExecuteScriptString(const cIName *s);        // 0x00945229
	virtual bool ExecuteScriptFile(const cIName *path);       // 0x00945198
	virtual bool ExecuteScriptResource(uint32_t id);          // 0x00944C72
	virtual bool AddToken(uint32_t key, cIGZUnknown *v);      // 0x00944891
	virtual bool AddToken(uint32_t key, uint32_t value);      // 0x0094489C
	virtual bool RemoveToken();                               // 0x009448CE
	virtual bool RemoveAllTokens();                           // 0x009448D9
	virtual bool PushVocabulary(cIScope *scope);              // 0x00944C4B
	virtual bool PopVocabulary();                             // 0x009448E4
	virtual ~cClassBA2E7953();                                // 0x00944C2F (deleting)

	bool Parse();                                 // 0x00944FB6
	bool GetLocalTranslation(const cIName *name, cIGZUnknown **out);   // 0x0094490C
	bool GetUint32(const cIName *s, uint32_t *out);        // 0x00944940
	bool SetNumber(const cIName *s);              // 0x009449BB
	bool parseParmValue(const cIName *name);      // 0x009449DD
	bool FlushPending();                          // 0x00944AC8
	bool NotifyToken(uint32_t arg);               // 0x00944636
	bool ResetDirty();                            // 0x009445B2
	bool FlushNumber();                           // 0x009445C8
	bool SetVar(uint32_t v);                      // 0x009445FD
	bool ResetPairs();                            // 0x00944EEA
	bool BeginNumber(const cIName *s);            // 0x00944F3C
	bool EndScope0();                             // 0x00944F7C
	bool EndScope1();                             // 0x00944F99

protected:
	uint32_t refs;              // +4
	cISourceG *source;          // +8
	cIListenerE *listener;      // +0xC
	cIViewF *view2;             // +0x10
	cScopeVec stack;            // +0x14
	cIGZUnknown *target;        // +0x20
	uint32_t state;             // +0x24
	const char *buffer;         // +0x28
	const char *cursor;         // +0x2C
	bool dirty;                 // +0x30
	char pad31[3];
	uint32_t value;             // +0x34
	bool pending;               // +0x38
	char pad39[3];
	uint32_t number;            // +0x3C
	cIGZUnknown *var;           // +0x40
	cChildVector pairs;         // +0x44
};

#pragma code_seg(".text$00944650")
bool cClassBA2E7953::QueryInterface(uint32_t iid, void **out)
{
	switch (iid)
	{
	case 1:
	case 0x5a2c1570:
		*out = this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg(".text$0094451C")
bool cClassBA2E7953::SetScriptTarget(cIGZUnknown *obj)
{
	if (source)
	{
		source->Release();
		source = 0;
	}
	if (listener)
	{
		listener->Release();
		listener = 0;
	}
	if (view2)
	{
		view2->Release();
		view2 = 0;
	}
	if (obj)
	{
		obj->AddRef();
		source = (cISourceG *)obj;
		obj->QueryInterface(0x1a2bdeb9, (void **)&listener);
		source->QueryInterface(0x1a2bdeba, (void **)&view2);
	}
	return true;
}
#pragma code_seg(".text$00944589")
bool cClassBA2E7953::SetContext(cIGZUnknown *p)
{
	if (target)
	{
		target->Release();
		target = 0;
	}
	target = p;
	if (p)
		p->AddRef();
	return true;
}
#pragma code_seg(".text$00944891")
bool cClassBA2E7953::AddToken(uint32_t key, cIGZUnknown *v)
{
	return stack.back()->S4(key, v);
}
#pragma code_seg(".text$0094489C")
bool cClassBA2E7953::AddToken(uint32_t key, uint32_t value)
{
	cIGZUnknown *v = (cIGZUnknown *)new cVarUIntRaw(value);
	return stack.back()->S4(key, v);
}
#pragma code_seg(".text$009448CE")
bool cClassBA2E7953::RemoveToken()
{
	return stack.back()->S5();
}
#pragma code_seg(".text$009448D9")
bool cClassBA2E7953::RemoveAllTokens()
{
	return stack.back()->S7();
}
#pragma code_seg(".text$009448E4")
bool cClassBA2E7953::PopVocabulary()
{
	if (stack.size() > 1)
	{
		stack.back()->Release();
		stack.pop_back();
		return true;
	}
	return false;
}
#pragma code_seg(".text$0094490C")
bool cClassBA2E7953::GetLocalTranslation(const cIName *name, cIGZUnknown **out)
{
	for (int i = stack.size(); --i >= 0;)
	{
		if (stack.at(i)->Lookup(name, out))
			return true;
	}
	return false;
}
#pragma code_seg(".text$00944940")
bool cClassBA2E7953::GetUint32(const cIName *s, uint32_t *out)
{
	cIVarVal *f;
	if (GetLocalTranslation(s, (cIGZUnknown **)&f))
	{
		bool r;
		if (f->GetType() == 6)
		{
			*out = *f->Ptr();
			r = true;
		}
		else
			r = false;
		f->Release();
		return r;
	}
	if (isdigit(*s->Data()))
	{
		*out = RZStringToULong(s->Data());
		return true;
	}
	return false;
}
#pragma code_seg(".text$009449BB")
bool cClassBA2E7953::SetNumber(const cIName *s)
{
	if (GetUint32(s, &number))
	{
		pending = true;
		return true;
	}
	return false;
}
#pragma code_seg(".text$009449DD")
bool cClassBA2E7953::parseParmValue(const cIName *name)
{
	if (!GetLocalTranslation(name, &var))
	{
		uint32_t n;
		cIGZUnknown *o;
		if (GetUint32(name, &n))
			o = (cIGZUnknown *)new cVarUIntRaw(n);
		else
			o = (cIGZUnknown *)new cVarStrRaw(name);
		var = o;
		o->AddRef();
	}
	return true;
}
#pragma code_seg(".text$00944AC8")
bool cClassBA2E7953::FlushPending()
{
	if (pending)
	{
		cPair p;
		p.num = 0;
		p.var = 0;
		pairs.PushBack(p);
		pairs.finish[-1].num = number;
		pairs.finish[-1].var = var;
		if (var)
			var->AddRef();
		if (listener)
			listener->OnValue(this, number, var);
		if (var)
		{
			var->Release();
			var = 0;
		}
		pending = false;
	}
	return true;
}
#pragma code_seg(".text$00944636")
bool cClassBA2E7953::NotifyToken(uint32_t arg)
{
	if (source)
		source->Token(this, arg);
	return true;
}
#pragma code_seg(".text$009445B2")
bool cClassBA2E7953::ResetDirty()
{
	dirty = false;
	if (source)
		source->Begin(this);
	return true;
}
#pragma code_seg(".text$009445C8")
bool cClassBA2E7953::FlushNumber()
{
	if (dirty)
	{
		if (listener)
			listener->OnNumber(this, value);
		if (view2)
			view2->Pairs(this, value, &pairs);
		dirty = false;
	}
	return true;
}
#pragma code_seg(".text$009445FD")
bool cClassBA2E7953::SetVar(uint32_t v)
{
	cIGZUnknown *o = (cIGZUnknown *)new cVarRaw;
	var = o;
	o->AddRef();
	((cIVarSet *)var)->m(v);
	return true;
}
#pragma code_seg(".text$00944F3C")
#pragma optimize("y", off)
bool cClassBA2E7953::BeginNumber(const cIName *s)
{
	if (GetUint32(s, (uint32_t *)&s))
	{
		value = (uint32_t)s;
		dirty = true;
		if (listener)
			listener->OnNumberBegin(this, value);
		ResetPairs();
		return true;
	}
	return false;
}
#pragma optimize("y", on)
#pragma code_seg(".text$00944F7C")
bool cClassBA2E7953::EndScope0()
{
	ResetPairs();
	if (source)
		source->End(this, 0);
	return true;
}
#pragma code_seg(".text$00944F99")
bool cClassBA2E7953::EndScope1()
{
	ResetPairs();
	if (source)
		source->End(this, 1);
	return true;
}
#pragma code_seg(".text$00945198")
bool cClassBA2E7953::ExecuteScriptFile(const cIName *path)
{
	cRZFileLocal f(path);
	bool ok;
	if (!f.Exists())
		ok = false;
	else
	{
		f.Open(1, 2, 1);
		if (f.Length() == 0)
			ok = false;
		else
		{
			uint32_t n = f.Length();
			buffer = new char[n + 1];
			f.ReadWithCount((void *)buffer, n);
			((char *)buffer)[n] = 0;
			ok = Parse();
			delete[] (char *)buffer;
		}
	}
	return ok;
}
#pragma code_seg(".text$00944C72")
bool cClassBA2E7953::ExecuteScriptResource(uint32_t id)
{
	cResPtr48 res;
	cIGZUnknown *obj = 0;
	bool ok;
	if (res->GetResource(id, &obj, 0))
	{
		cIResData *data = 0;
		ok = obj->QueryInterface(0xc56b8f08, (void **)&data);
		if (ok)
		{
			uint32_t n = data->Size();
			char *buf = new char[n];
			data->Read(buf, n);
			data->Release();
			data = 0;
			cRZString str(buf, n);
			delete[] buf;
			ok = ExecuteScriptString((const cIName *)(cIGZString *)&str);
		}
		res->ReleaseResource(id, &obj);
	}
	else
		ok = false;
	return ok;
}
#pragma code_seg(".text$00944C4B")
bool cClassBA2E7953::PushVocabulary(cIScope *scope)
{
	if (scope)
	{
		scope->AddRef();
		stack.PushBack(scope);
		return true;
	}
	return false;
}
#pragma code_seg(".text$00945229")
bool cClassBA2E7953::ExecuteScriptString(const cIName *s)
{
	buffer = s->Data();
	return Parse();
}
#pragma code_seg(".text$00944B7E")
cClassBA2E7953::~cClassBA2E7953()
{
	if (var)
	{
		var->Release();
		var = 0;
	}
	SetScriptTarget(0);
	while (PopVocabulary())
		;
	stack.back()->Release();
	cScopeVec *v = &stack;
	v->Erase(v->start, v->finish);
	pairs.Destroy();
	if (stack.start)
		RZSTLFree(stack.start);
}
#pragma code_seg()
