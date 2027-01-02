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
#include "cIGZString.h"
#include <new>

template <int N> struct Idx {};
template <class B, int N> struct FillB : FillB<B, N - 1> { virtual void f(Idx<N>) = 0; };
template <class B> struct FillB<B, 0> : B {};

#define SLOTU(name, off, ret, args) struct name : FillB<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };

// a name string (the cIGZString slots used here)
struct cIName : FillB<cIGZUnknown, 0x18 / 4 - 3> { virtual const char *Data() const = 0; };

// a scope object on the stack (class 0xBA2E7954)
struct cIScope : public cIGZUnknown
{
	virtual void S3();
	virtual bool S4(uint32_t key, cIGZUnknown *var);
	virtual bool S5();
	virtual bool Lookup(const cIName *name, cIGZUnknown **out);
	virtual bool S7();
};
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
	bool NextToken(cIGZString **out, int32_t *kind, bool textMode);   // 0x00944D45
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

#pragma code_seg(".text$00944EEA")
bool cClassBA2E7953::ResetPairs()
{
	cChildVector *v = &pairs;
	uint32_t i = 0;
	for (; i < (uint32_t)pairs.size(); i++)
	{
		cIGZUnknown *o = pairs.start[i].var;
		if (o)
			o->Release();
	}
	v->EraseRange(v->start, v->finish);
	if (var)
	{
		var->Release();
		var = 0;
	}
	return true;
}
#pragma code_seg()
