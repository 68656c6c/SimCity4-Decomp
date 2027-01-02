// flags: o1
// cAdDerived (vtable 0x00AD2164, names inferred; the "BackEnd%d" log backend):
// constructors, Output (timestamped message writer) and the base-class dump
// DumpOutputLevels. Base layout copied from h2_adbase.cpp.
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cAdTree.h"
#include "cIFxAd.h"

// output sink (stream-like): Write(const char*) at slot 0xE, Write(cRZString&) at 0xF
struct cAdOutBase {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
    virtual void WriteC(const char *s) = 0; virtual void WriteS(const cRZString &s) = 0; };

struct cF99Svc { int p; cF99Svc(); ~cF99Svc(); };                       // 0x5C3E80 / 0x5C3EE0
struct cF99Time { unsigned t; cF99Time(); int Hour(); int Minute(); };  // 0x470B50 / 0x417870 / 0x4178B0
void *__cdecl F99RbInc(void *node);                                     // 0x0040D4C0
void __cdecl LevelDescriptionFromLogLevel(int svc, int value, cRZString *out);   // 0x00933BA6
extern const char *g_f99Time;   // 0xB169CC
extern const char *g_f99Sep;    // 0xB169D0
struct cF99Mgr {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0;
    virtual cIFxAd *GetBackend() = 0; };
cF99Mgr *F99GetSvc();            // 0x008793EC
extern int g_f99Count;  // 0xB63314

struct cAdPair { cRZString key; int value; cAdPair(const cRZString &k, int v) : key(k, 0, (uint32_t)-1), value(v) {} };
template <class T> struct cAdSP { T *p; cAdSP() : p(0) {} ~cAdSP() { if (p) p->Release(); } void Assign(T *q); };  // Assign 0x005447B0

class cAdBase
{
public:
	cAdBase();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Slot3(const char *key, int value);
	virtual bool Slot4(const char *key, int value);
	virtual int Slot5(const char *key);
	virtual void DumpOutputLevels(cAdOutBase *out);
	virtual void Output(const char *a, int b, const char *c) = 0;
	virtual void Slot8(const char *key);
	virtual void Slot9(uint32_t a);
	virtual ~cAdBase();

protected:
	cAdTree tree;               // +4
	int refCount;               // +0x10
	int defaultValue;           // +0x14
	cAdSP<cIFxAd> ptr;          // +0x18
	cRZString name;             // +0x1C
};

class cAdDerived : public cAdBase
{
public:
	cAdDerived();
	cAdDerived(const char *n, cIFxAd *p, bool flag);
	virtual void Output(const char *a, int b, const char *c);
	virtual ~cAdDerived() {}
protected:
	bool flag;                  // +0x30
	char ts[11];                // +0x31
	int period;                 // +0x3C
	int counter;                // +0x40
};

void __cdecl F99Two(char *dst, unsigned n);  // 0x009352C0 (bound)

#pragma code_seg(".text$009352E7")
cAdDerived::cAdDerived()
{
	flag = false;
	ptr.Assign(F99GetSvc()->GetBackend());
	name.Sprintf("BackEnd%d", g_f99Count++);
	counter = 0;
	ts[0] = 0;
	period = 1;
}

#pragma code_seg(".text$00935361")
cAdDerived::cAdDerived(const char *n, cIFxAd *p, bool f)
{
	flag = f;
	name.FromChar(n, strlen(n));
	ptr.Assign(p);
	if (flag)
		strcpy(ts, g_f99Time);
	else
		ts[0] = 0;
	counter = 0;
	period = 1;
}

#pragma code_seg(".text$009353CC")
void cAdDerived::Output(const char *a, int b, const char *c)
{
	if (ptr.p)
	{
		static size_t sepLen = strlen(g_f99Sep);
		int extra = 0;
		if (flag)
		{
			cF99Time t;
			F99Two(ts, t.Hour());
			F99Two(ts + 3, t.Minute());
			F99Two(ts + 6, t.t % 60);
			extra = 9;
		}
		size_t la = strlen(a);
		size_t lc = strlen(c);
		size_t total = sepLen + lc + la + extra;
		if (total < 0xf80)
		{
			char buf[0xf80];
			memcpy(buf, ts, extra);
			char *d = buf + extra;
			memcpy(d, a, la);
			d += la;
			memcpy(d, g_f99Sep, sepLen);
			d += sepLen;
			memcpy(d, c, lc);
			buf[total] = 0;
			ptr.p->WriteC(buf);
		}
		else
		{
			cIFxAd *s = ptr.p;
			s->WriteC(ts);
			s->WriteC(a);
			s->WriteC(": ");
			s->WriteC(c);
		}
		if (counter++ % period == 0)
			ptr.p->Flush();
	}
}

#pragma code_seg(".text$009355DA")
void cAdBase::DumpOutputLevels(cAdOutBase *out)
{
	cF99Svc svc;
	out->WriteC("Backend ");
	out->WriteS(name);
	out->WriteC(":\n");
	out->WriteC("-------------\n");
	cRZString tmp;
	LevelDescriptionFromLogLevel(svc.p, defaultValue, &tmp);
	out->WriteC("All unspecified groups showing ");
	out->WriteS(tmp);
	out->WriteC("\n");
	for (void *n = *(void **)((char *)tree.header + 8); n != tree.header; n = F99RbInc(n))
	{
		LevelDescriptionFromLogLevel(svc.p, *(int *)((char *)n + 0x24), &tmp);
		out->WriteC("Group '");
		out->WriteS(*(cRZString *)((char *)n + 0x10));
		out->WriteC("' showing ");
		out->WriteS(tmp);
		out->WriteC("\n");
	}
	out->WriteC("-------------\n");
}
#pragma code_seg()
