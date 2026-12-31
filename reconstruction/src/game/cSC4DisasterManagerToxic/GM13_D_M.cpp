#include "cParseError.h"
extern char G13s[];
struct G13Cmd { void Parse(int); };
#pragma code_seg(".text$00676030")
void G13Cmd::Parse(int)
{
    throw nSCRes::cParseError(G13s);
}
#pragma code_seg()
struct G13Obj { virtual void v0(); virtual void AddRef(); virtual void Release(); int Count(int); };
struct G13Main { char unknown_0x00[0x14]; void **lst; char unknown_0x18[0x14]; G13Obj *Find(); };
struct G13Sec2 { int GetToxicCountInCellRect(int); };
#pragma code_seg(".text$0057F180")
int G13Sec2::GetToxicCountInCellRect(int a)
{
	void **l = *(void ***)((char *)this - 0x10);
	if (*l == (void *)l) return 0;
	G13Main *m = (G13Main *)((char *)this - 0x24);
	G13Obj *o = m->Find();
	if (o) o->AddRef();
	int r = o->Count(a);
	if (o) o->Release();
	return r;
}
#pragma code_seg()
