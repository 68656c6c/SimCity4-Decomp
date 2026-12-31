typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

#include "cRZAutoRefCount.h"

struct sInfo;
struct sBp { char unknown_0x00[0x1c]; char f1c; };
struct cMapNode { char unknown_0x00[0x14]; sInfo *value; };
struct cMapIt { cMapNode *node; cMapIt() {} cMapIt(const cMapIt &o) : node(o.node) {} };
struct cDbgMap
{
	cDbgMap *header;
	cMapIt find(const int &k);
};
#include <vector>
struct cOutIf { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(const char *p, uint32_t n); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void v9(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void v13(); virtual void vfn_0x38(); virtual void vfn_0x3c(int x); };
struct sBpB { char unknown_0x00[0x1c]; char f1c; char unknown_0x1d[3]; char unknown_0x20[4]; std::vector<char> v; };

struct Obj15
{
	sBp *Fn8B42C0(sInfo *info, uint32_t a, uint32_t b, bool create, char *p);
	void Fn8B1B80(sInfo *info, uint32_t a, uint32_t b, char *p);
	void Post8AEC60(uint32_t key);
	bool GetBreakpointExists(int key, uint32_t a, uint32_t b);
	bool fn8B4EC0(int key, uint32_t a, uint32_t b, bool v);
	bool ToggleBreakpointExists(int key, uint32_t a, uint32_t b);
	bool GetBreakpointEnabled(int key, uint32_t a, uint32_t b);
	bool fn8B5070(int key, uint32_t a, uint32_t b, bool v);
	bool GetBreakpointCondition(int key, uint32_t a, uint32_t b, cOutIf *out);
	bool fn8B51A0(int key, uint32_t a, uint32_t b, uint32_t x);
};

#pragma code_seg(".text$008B4E60")
bool Obj15::GetBreakpointExists(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
			return Fn8B42C0(info, a, b, false, (char *)&k) != 0;
	}
	return false;
}

#pragma code_seg(".text$008B4F60")
bool Obj15::ToggleBreakpointExists(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
		{
			char changed = 0;
			Fn8B1B80(info, a, b, &changed);
			if (!changed)
				Fn8B42C0(info, a, b, true, &changed);
			if (changed)
				Post8AEC60(key);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$008B5000")
bool Obj15::GetBreakpointEnabled(int key, uint32_t a, uint32_t b)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	if (it.node != (cMapNode *)m->header)
	{
		sInfo *info = it.node->value;
		if (info)
		{
			sBp *bp = Fn8B42C0(info, a, b, false, (char *)&k);
			return bp && bp->f1c;
		}
	}
	return false;
}

#pragma code_seg(".text$008B5110")
bool Obj15::GetBreakpointCondition(int key, uint32_t a, uint32_t b, cOutIf *out)
{
	cDbgMap *m = &FLD(cDbgMap, 0x3c);
	int k = key;
	cMapIt it = m->find(k);
	sInfo *info;
	if (it.node != (cMapNode *)m->header)
		info = it.node->value;
	else
		info = 0;
	out->vfn_0x3c(0);
	if (info)
	{
		sBpB *bp = (sBpB *)Fn8B42C0(info, a, b, false, (char *)&k);
		if (bp)
		{
			out->vfn_0xc(&bp->v[0], bp->v.size());
			return true;
		}
	}
	return false;
}

#pragma code_seg()
