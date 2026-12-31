// flags: o1
// Small helpers in 0x929600-0x929A00 (names unknown).
#include <stdarg.h>
#include "gzcom.h"
#include "cIGZString.h"

struct sEnt3F83 { uint32_t a; const char *b; uint32_t c; };
struct sEnt1F83 { uint32_t a, b, c; };
struct cSndObjQ78 { bool QI(uint32_t iid, void **out); };   // 0x00913292

struct cReg6F83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
    virtual void Reg3(uint32_t a, const char *b, uint32_t c) = 0; };
struct cReg9F83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual void Reg1(uint32_t a) = 0; };
struct cLogF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0;
    virtual int Log(const char *buf, int n, int level) = 0; };

extern "C" int __cdecl _vsnprintf(char *, size_t, const char *, va_list);   // 0x009EFBC1

// quote a string containing a blank or a tab
#pragma code_seg(".text$00929740")
void __stdcall QuoteStringF83(const cIGZString *src, cIGZString *dst)
{
	if (dst != src)
		*dst = *src;
	if (src->Find(" ", 0, true) != -1 || src->Find("\t", 0, true) != -1)
	{
		dst->Insert(0, "\"", 1);
		dst->Append("\"", 1);
	}
}

class cQ5F83
{
public:
	virtual void v0();
	virtual uint32_t AddRef();
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x009297B0
};

#pragma optimize("y", off)
#pragma code_seg(".text$009297B0")
bool cQ5F83::QueryInterface(uint32_t iid, void **out)
{
	if (iid == 0x4B99446A) {
		*out = this;
		AddRef();
		return true;
	}
	if (iid == 0xB903CC5) {
		*out = this;
		AddRef();
		return true;
	}
	return ((cSndObjQ78 *)((char *)this + 4))->QI(iid, out);
}
#pragma optimize("", on)

struct cLoopF83
{
	bool RegisterCommands(const sEnt3F83 *arr, uint32_t n);   // 0x00929844
	bool UnregisterCommands(const sEnt1F83 *arr, uint32_t n); // 0x00929881
};

#pragma code_seg(".text$00929844")
bool cLoopF83::RegisterCommands(const sEnt3F83 *arr, uint32_t n)
{
	if (n)
	{
		do
		{
			if (!arr->a || !arr->b || !*arr->b)
				break;
			((cReg6F83 *)this)->Reg3(arr->a, arr->b, arr->c);
			arr++;
		} while (--n);
	}
	return true;
}

#pragma code_seg(".text$00929881")
bool cLoopF83::UnregisterCommands(const sEnt1F83 *arr, uint32_t n)
{
	if (n)
	{
		do
		{
			if (!arr->a)
				break;
			((cReg9F83 *)this)->Reg1(arr->a);
			arr++;
		} while (--n);
	}
	return true;
}

#pragma code_seg(".text$009298AE")
int __cdecl ExecuteCommandFormatted_009298AE(cLogF83 *obj, const char *fmt, int level, ...)
{
	char buf[0x200];
	va_list ap = (va_list)&level;
	int n = _vsnprintf(buf, 0x1ff, fmt, ap);
	if (n > 0)
	{
		buf[0x1ff] = 0;
		return obj->Log(buf, n, level);
	}
	return 2;
}
#pragma code_seg()
