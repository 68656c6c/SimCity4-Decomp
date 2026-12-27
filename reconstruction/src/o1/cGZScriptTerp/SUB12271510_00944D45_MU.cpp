// flags: o1
// cClassBA2E7953_00944D45 (name not known; class ID 0xBA2E7953, constructor
// 0x00945404, vtable 0x00AD4718): a parser/builder for nested variable
// scopes. It keeps a stack of scope objects (cClassBA2E7954, vtable
// 0x00AD4764) and a pending value (flag +0x38, number +0x3C, variable object
// +0x40) plus a list of collected (number, variable) pairs at +0x44. Source
// views at +8/+0xC/+0x10, a target at +0x20 and the text buffer at +0x28. All
// names are inferred.
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cIGZString.h"
#include <new>

template <int N> struct Idx_00944D45 {};
template <class B, int N> struct FillB_00944D45 : FillB_00944D45<B, N - 1> { virtual void f(Idx_00944D45<N>) = 0; };
template <class B> struct FillB_00944D45<B, 0> : B {};

#define SLOTU_00944D45(name, off, ret, args) struct name : FillB_00944D45<cIGZUnknown, (off) / 4 - 3> { virtual ret m args = 0; };
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1);
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};

// the resource service pointer (cResPtr48_00944D45: constructor 0x004496C0, destructor 0x004495C0)
struct cIResSvc_00944D45 : public FillB_00944D45<cIGZUnknown, 0x94 / 4 - 3>
{
	virtual bool GetResource_00944D45(uint32_t id, cIGZUnknown **out, uint32_t flag) = 0;   // slot 37
	virtual void ReleaseResource_00944D45(uint32_t id, cIGZUnknown **res) = 0;               // slot 38
};
struct cResPtr48_00944D45
{
	cIResSvc_00944D45 *p;
	cResPtr48_00944D45();
	~cResPtr48_00944D45();
	cIResSvc_00944D45 *operator->() const { return p; }
};
// a readable resource (interface 0xC56B8F08)
struct cIResData_00944D45 : public FillB_00944D45<cIGZUnknown, 0x6c / 4 - 3>
{
	virtual bool Read(void *buf, uint32_t n) = 0;   // slot 27
	virtual void pad28_00944D45() = 0; virtual void pad29_00944D45() = 0; virtual void pad30_00944D45() = 0; virtual void pad31_00944D45() = 0;
	virtual void pad32_00944D45() = 0; virtual void pad33_00944D45() = 0; virtual void pad34_00944D45() = 0; virtual void pad35_00944D45() = 0;
	virtual void pad36_00944D45() = 0; virtual void pad37_00944D45() = 0; virtual void pad38_00944D45() = 0; virtual void pad39_00944D45() = 0;
	virtual void pad40_00944D45() = 0; virtual void pad41_00944D45() = 0; virtual void pad42_00944D45() = 0; virtual void pad43_00944D45() = 0;
	virtual void pad44_00944D45() = 0; virtual void pad45_00944D45() = 0; virtual void pad46_00944D45() = 0; virtual void pad47_00944D45() = 0;
	virtual void pad48_00944D45() = 0; virtual void pad49_00944D45() = 0; virtual void pad50_00944D45() = 0; virtual void pad51_00944D45() = 0;
	virtual uint32_t Size() = 0;                    // slot 52
};
// a name string (the cIGZString slots used here)
struct cIName_00944D45 : FillB_00944D45<cIGZUnknown, 0x18 / 4 - 3> { virtual const char *Data() const = 0; };

// stand-in for cRZFile (0x80 bytes); its methods are called directly
struct cRZFileLocal_00944D45
{
	char body[0x80];
	cRZFileLocal_00944D45(const cIName_00944D45 *path);   // 0x00918C00
	~cRZFileLocal_00944D45();                    // 0x00918C70
	bool Exists();                      // 0x0091AB92
	bool Open(uint32_t access, uint32_t create, uint32_t share);   // 0x00919B00
	int32_t Length();                   // 0x009186F5
	bool ReadWithCount(void *data, uint32_t &count);   // 0x009192A9
};
// a scope object on the stack (class 0xBA2E7954)
struct cIScope_00944D45 : public cIGZUnknown
{
	virtual void S3();
	virtual bool S4(uint32_t key, cIGZUnknown *var);
	virtual bool S5_00944D45();
	virtual bool Lookup(const cIName_00944D45 *name, cIGZUnknown **out);
	virtual bool S7_00944D45();
};
// a variable object
struct cIVarBase_00944D45 : public cIGZUnknown { virtual uint32_t GetType_00944D45() = 0; };
struct cIVarVal_00944D45 : FillB_00944D45<cIVarBase_00944D45, 0x124 / 4 - 4> { virtual uint32_t *Ptr_00944D45() = 0; };
struct cIListenerE_00944D45 : public cIGZUnknown
{
	virtual void OnNumberBegin_00944D45(void *src, uint32_t value);   // slot 3
	virtual void OnNumber_00944D45(void *src, uint32_t value);        // slot 4
	virtual void OnValue_00944D45(void *src, uint32_t number, cIGZUnknown *var);   // slot 5
};
struct cISourceG_00944D45 : public cIGZUnknown
{
	virtual void Begin_00944D45(void *self);                          // slot 3
	virtual void End(void *self, uint32_t flag);             // slot 4
	virtual void Token_00944D45(void *self, uint32_t arg);            // slot 5
};
struct cIViewF_00944D45 : public cIGZUnknown
{
	virtual void Pairs_00944D45(void *self, uint32_t value, void *pairs);   // slot 3
};

struct cVarUIntRaw_00944D45 { cVarUIntRaw_00944D45(uint32_t v); char pad[0x14]; };   // 0x00915D6D
struct cVarStrRaw_00944D45 { cVarStrRaw_00944D45(const cIName_00944D45 *s); char pad[0x14]; };   // 0x00915CDE
struct cScope54_00944D45 { cScope54_00944D45(); char pad[0x14]; };   // 0x009453D4

struct cScopeVec_00944D45
{
	cIScope_00944D45 **start; cIScope_00944D45 **finish; cIScope_00944D45 **endOfStorage_00944D45;
	cScopeVec_00944D45() : start(0), finish(0), endOfStorage_00944D45(0) {}
	uint32_t size() const { return finish - start; }
	cIScope_00944D45 *back() { return *(finish - 1); }
	cIScope_00944D45 *&at(uint32_t i) { return start[i]; }
	void pop_back() { --finish; }
	void PushBack_00944D45(cIScope_00944D45 *const &p);           // 0x008FF785
	cIScope_00944D45 **Erase(cIScope_00944D45 **a, cIScope_00944D45 **b);   // 0x009A1ADD
};
struct cPair_00944D45 { uint32_t num; cIGZUnknown *var; };
// a vector of pairs with a custom allocator (+0x10)
struct cChildVector_00944D45
{
	cPair_00944D45 *start; cPair_00944D45 *finish; cPair_00944D45 *endOfStorage_00944D45; uint32_t pad0C; void *alloc; uint32_t pad14;
	cChildVector_00944D45();                  // 0x00944A77
	void Destroy();                  // 0x009446E4
	void PushBack_00944D45(const cPair_00944D45 &p);   // 0x00944A48
	void EraseRange_00944D45(cPair_00944D45 *first, cPair_00944D45 *last);   // 0x00944B4E
	int size() const { return finish - start; }
};
extern "C" int __cdecl isdigit(int c);
uint32_t RZStringToULong_00944D45(const char *s);   // 0x0090FE93
void RZSTLFree_00944D45(void *p);                   // 0x0090CF63
struct cVarRaw_00944D45 { cVarRaw_00944D45(); char pad[0x14]; };   // 0x009166D4
SLOTU_00944D45(cIVarSet, 0xe0, void, (uint32_t))

class cClassBA2E7953_00944D45
{
public:
	cClassBA2E7953_00944D45();
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x00944650
	virtual uint32_t AddRef();                                // 0x00968B60 (shared)
	virtual uint32_t Release();                               // 0x008D29B9 (shared)
	virtual bool SetSource_00944D45(cIGZUnknown *obj);                 // 0x0094451C
	virtual bool SetTarget_00944D45(cIGZUnknown *p);                   // 0x00944589
	virtual bool S5_00944D45(uint32_t v);                              // 0x009D8564 (shared)
	virtual bool SetBuffer_00944D45(const cIName_00944D45 *s);                  // 0x00945229
	virtual bool LoadFile_00944D45(const cIName_00944D45 *path);                // 0x00945198
	virtual bool LoadResource_00944D45(uint32_t id);                   // 0x00944C72
	virtual bool AddUInt_00944D45(uint32_t key, uint32_t value);       // 0x0094489C
	virtual bool Top4_00944D45(uint32_t key, cIGZUnknown *v);          // 0x00944891
	virtual bool Top5_00944D45();                                      // 0x009448CE
	virtual bool Top7_00944D45();                                      // 0x009448D9
	virtual bool AddScope_00944D45(cIScope_00944D45 *scope);                    // 0x00944C4B
	virtual bool PopScope_00944D45();                                  // 0x009448E4
	virtual ~cClassBA2E7953_00944D45();                                // 0x00944C2F (deleting)

	bool Parse_00944D45();                                 // 0x00944FB6
	bool NextToken(cIGZString **out, int32_t *kind, bool textMode);   // 0x00944D45
	bool FindVar_00944D45(const cIName_00944D45 *name, cIGZUnknown **out);   // 0x0094490C
	bool ParseUInt_00944D45(const cIName_00944D45 *s, uint32_t *out);        // 0x00944940
	bool SetNumber_00944D45(const cIName_00944D45 *s);              // 0x009449BB
	bool EnsureVar_00944D45(const cIName_00944D45 *name);           // 0x009449DD
	bool FlushPending_00944D45();                          // 0x00944AC8
	bool NotifyToken_00944D45(uint32_t arg);               // 0x00944636
	bool ResetDirty_00944D45();                            // 0x009445B2
	bool FlushNumber_00944D45();                           // 0x009445C8
	bool SetVar_00944D45(uint32_t v);                      // 0x009445FD
	bool ResetPairs_00944D45();                            // 0x00944EEA
	bool BeginNumber_00944D45(const cIName_00944D45 *s);            // 0x00944F3C
	bool EndScope0_00944D45();                             // 0x00944F7C
	bool EndScope1_00944D45();                             // 0x00944F99

protected:
	uint32_t refs;              // +4
	cISourceG_00944D45 *source;          // +8
	cIListenerE_00944D45 *listener;      // +0xC
	cIViewF_00944D45 *view2;             // +0x10
	cScopeVec_00944D45 stack;            // +0x14
	cIGZUnknown *target;        // +0x20
	uint32_t state;             // +0x24
	const char *buffer;         // +0x28
	const char *cursor;         // +0x2C
	bool dirty;                 // +0x30
	char pad31_00944D45[3];
	uint32_t value;             // +0x34
	bool pending;               // +0x38
	char pad39_00944D45[3];
	uint32_t number;            // +0x3C
	cIGZUnknown *var;           // +0x40
	cChildVector_00944D45 pairs;         // +0x44
};

#pragma code_seg(".text$00944D45")
bool cClassBA2E7953_00944D45::NextToken(cIGZString **out, int32_t *kind, bool textMode)
{
    if (!cursor)
    {
        return false;
    }
    cIGZString *s = new cRZString;
    *out = s;
    if (!s)
    {
        return false;
    }
    s->AddRef();
    if (textMode && *cursor)
    {
        if (*cursor != '<')
        {
            const char *start;
            start = cursor;
            do
            {
                if (*cursor == '<')
                {
                    break;
                }
                cursor++;
            }
            while (*cursor);
            (*out)->FromChar(start, cursor - start);
            *kind = 0;
            return true;
        }
    }
    while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r')
    {
        cursor++;
    }
    const char *start = cursor;
    char c = *start;
    if (!c)
    {
        (*out)->Release();
        *out = 0;
        return false;
    }
    if (c == '"')
    {
        cursor++;
        start = cursor;
        if (!*start)
        {
            (*out)->Release();   // (*out keeps the released pointer on this path)
            return false;
        }
        while (*cursor && *cursor != '"')
        {
            cursor++;
        }
        uint32_t len = cursor - start;
        if (*cursor == '"')
        {
            cursor++;
        }
        (*out)->FromChar(start, len);
        *kind = 0;
        return true;
    }
    if (c == '<')
    {
        (*out)->FromChar("<");
        *kind = 2;
        cursor++;
        return true;
    }
    if (c == '>')
    {
        (*out)->FromChar(">");
        *kind = 3;
        cursor++;
        return true;
    }
    if (c == '=')
    {
        (*out)->FromChar("=");
        *kind = 4;
        cursor++;
        return true;
    }
    do
    {
        if (strchr(" \t\n\r\"<>=", *cursor))
        {
            break;
        }
        cursor++;
    }
    while (*cursor);
    (*out)->FromChar(start, cursor - start);
    *kind = 1;
    return true;
}
#pragma code_seg()

// runs the tokenizer over the text buffer; false if it stops in the error state (10)
#pragma code_seg(".text$00944FB6")
bool cClassBA2E7953_00944D45::Parse_00944D45()
{
	cIGZString *tok;
	int32_t kind;
	if (state != 0)
		return false;
	cursor = buffer;
	state = 1;
	ResetDirty_00944D45();
	tok = 0;
	while (NextToken(&tok, &kind, state == 1))
	{
		if (state == 10 || state == 9)
			break;
		cIGZString *s = tok;
		switch (state)
		{
		case 1:
			if (kind < 0)
				goto bad;
			if (kind > 1)
			{
				if (kind != 2)
					goto bad;
				state = 2;
			}
			else
				NotifyToken_00944D45((uint32_t)s);
			break;
		case 2:
			switch (kind)
			{
			case 1:
				state = BeginNumber_00944D45((const cIName_00944D45 *)s) ? 3 : 6;
				break;
			case 3:
				state = 1;
				break;
			default:
				state = 10;
			}
			break;
		case 3:
			switch (kind)
			{
			case 1:
				FlushPending_00944D45();
				state = SetNumber_00944D45((const cIName_00944D45 *)s) ? 4 : 7;
				break;
			case 3:
				FlushPending_00944D45();
				FlushNumber_00944D45();
				state = 1;
				break;
			default:
				state = 10;
			}
			break;
		case 4:
			switch (kind)
			{
			case 1:
				FlushPending_00944D45();
				state = SetNumber_00944D45((const cIName_00944D45 *)s) ? 4 : 7;
				break;
			case 3:
				FlushPending_00944D45();
				FlushNumber_00944D45();
				state = 1;
				break;
			case 4:
				state = 5;
				break;
			default:
				state = 10;
			}
			break;
		case 5:
			switch (kind)
			{
			case 0:
				SetVar_00944D45((uint32_t)s);
				state = 3;
				break;
			case 1:
				EnsureVar_00944D45((const cIName_00944D45 *)s);
				state = 3;
				break;
			default:
				state = 10;
			}
			break;
		case 6:
			if (kind == 3)
				state = 1;
			break;
		case 7:
			switch (kind)
			{
			case 1:
				state = SetNumber_00944D45((const cIName_00944D45 *)s) ? 4 : 7;
				break;
			case 3:
				FlushNumber_00944D45();
				state = 1;
				break;
			case 4:
				state = 8;
				break;
			default:
			bad:
				state = 10;
				break;
			}
			break;
		case 8:
			if (kind == 1 || kind == 0)
				state = 3;
			else
				state = 10;
			break;
		}
		s->Release();
		tok = 0;
	}
	cursor = 0;
	if (state == 10)
		EndScope0_00944D45();
	else
		EndScope1_00944D45();
	bool ok = state != 10;
	state = 0;
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
