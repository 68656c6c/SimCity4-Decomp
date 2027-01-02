// flags: o1
// More members of unnamed framework classes (0x929600-0x929F00).
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "sNodeF83.h"

template<int N> struct IdxF83 {};
template<int N> struct FillF83 : FillF83<N - 1> { virtual void f(IdxF83<N>) = 0; };
template<> struct FillF83<0> {};

sNodeF83 *__cdecl TreeNextF83(sNodeF83 *n);   // 0x0040D4C0
sNodeF83 *__cdecl TreePrevF83(sNodeF83 *n);   // 0x0040D500
struct VarF83 { VarF83(int v); ~VarF83(); unsigned char d[0x14]; };   // 0x009166D4, 0x00915EB5
struct SinkF83 { void Add(const cRZString &s); void Clear(); };   // 0x004580E0, 0x0043ABA0

struct cNamesF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
	virtual bool Valid(unsigned *i) = 0;                              // 14
	virtual void v15() = 0;
	virtual void GetName(cRZString *out, unsigned i) = 0;             // 16
	void Collect(SinkF83 *sink);                                      // 0x00929609
};
#pragma code_seg(".text$00929609")
void cNamesF83::Collect(SinkF83 *sink)
{
	sink->Clear();
	for (unsigned i = 1; i <= 0x2c; i++)
	{
		if (Valid(&i))
		{
			cRZString s;
			GetName(&s, i);
			sink->Add(s);
		}
	}
}

struct cSetF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void Put(unsigned iid, const VarF83 &v) = 0;     // 7
	void SetStatusParameterValue(int arg);                       // 0x009296A5
};
#pragma code_seg(".text$009296A5")
void cSetF83::SetStatusParameterValue(int arg)
{
	Put(0x2B999D2B, VarF83(arg));
}

struct cChkF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual int Get(unsigned a) = 0;      // 6
	bool ValidateParameter(unsigned a, unsigned b);   // 0x009296D5
};
#pragma code_seg(".text$009296D5")
bool cChkF83::ValidateParameter(unsigned a, unsigned b)
{
	if (Get(a) && b == 0xFF)
		return true;
	return false;
}

struct IFwF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual int Fw(unsigned b, cIGZUnknown *o, unsigned c) = 0; };   // 8
struct cOutF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
	virtual bool Lookup(unsigned a, unsigned b, unsigned *pb, cIGZUnknown **out) = 0;   // 9
	unsigned f4;
	IFwF83 *p8;
	int ExecuteCommand(unsigned a, unsigned b, unsigned c);   // 0x00929994
};
#pragma code_seg(".text$00929994")
int cOutF83::ExecuteCommand(unsigned a, unsigned b, unsigned c)
{
	cIGZUnknown *out = 0;
	if (p8)
	{
		if (Lookup(a, b, &b, &out))
		{
			int r = p8->Fw(b, out, c);
			if (out)
				out->Release();
			return r;
		}
		if (out)
			out->Release();
	}
	return 2;
}

struct cSetCF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void Resize(unsigned n, unsigned arg) = 0;   // 7
	unsigned f4;
	struct { sNodeF83 *header; unsigned count; } m;       // +8, +0xC
	void AppendParameter(unsigned arg);                   // 0x00929E19
};
#pragma code_seg(".text$00929E19")
void cSetCF83::AppendParameter(unsigned arg)
{
	unsigned n = 0;
	if (m.count)
		n = TreePrevF83(m.header)->key + 1;
	Resize(n, arg);
}

struct IQueryF83 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual int Q(unsigned a, unsigned b); };
struct cFindF83
{
	char unknown_0x00[0x24];
	sNodeF83 *header;       // map header at +0x24
	void *GetCommandID(unsigned a);   // 0x00929EE0
};
#pragma code_seg(".text$00929EE0")
void *cFindF83::GetCommandID(unsigned a)
{
	sNodeF83 *e = header;
	for (sNodeF83 *it = e->left; it != e; it = TreeNextF83(it))
	{
		if (!((IQueryF83 *)((char *)it + 0x18))->Q(a, 0))
			return it->value;
	}
	return 0;
}
#pragma code_seg()

struct IItemF83 : FillF83<55> { virtual bool GetStr(cIGZString *out) = 0; };   // 55
struct IListF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
	virtual IItemF83 *Item(unsigned i) = 0;     // 5
	virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
	virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
	virtual int First() = 0;                    // 13
	virtual int Next(unsigned i) = 0;           // 14
};
struct IProvF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
    virtual bool GetById(unsigned id, cIGZString *s, unsigned z) = 0; };   // 11
struct cJoinF83
{
	char unknown_0x00[8];
	IProvF83 *p8;
	bool ConvertCommandToString(unsigned id, IListF83 *list, cIGZString *out);   // 0x0092A720
	void Quote(const cIGZString *src, cIGZString *dst);   // 0x00929740
	bool ConvertCommandOutputToString(IListF83 *list, cIGZString *out);   // 0x0092A810
};
#pragma code_seg(".text$0092A810")
bool cJoinF83::ConvertCommandOutputToString(IListF83 *list, cIGZString *out)
{
	cRZString s;
	out->Resize(0);
	int first = list->First();
	for (int i = first; i != -1; i = list->Next(i))
	{
		list->Item(i)->GetStr(&s);
		Quote(&s, &s);
		if (i != first)
			out->Append(" ", 1);
		out->Append(s);
	}
	return true;
}
#pragma code_seg(".text$0092A720")
bool cJoinF83::ConvertCommandToString(unsigned id, IListF83 *list, cIGZString *out)
{
	out->Erase(0, (unsigned)-1);
	if (p8)
	{
		cRZString s;
		if (p8->GetById(id, &s, 0))
		{
			Quote(&s, &s);
			out->Append(s);
			if (list)
			{
				for (int i = list->First(); i != -1; i = list->Next(i))
				{
					list->Item(i)->GetStr(&s);
					Quote(&s, &s);
					out->Append(" ", 1);
					out->Append(s);
				}
			}
			return true;
		}
	}
	return false;
}
#pragma code_seg()
