typedef unsigned int uint32_t;

#include "cRZAutoRefCount.h"

struct sInfo_008B4EC0;
struct sBp_008B4EC0 { char pad[0x1c]; char f1c; };
struct cMapNode_008B4EC0 { char pad[0x14]; sInfo_008B4EC0 *value; };
struct cMapIt_008B4EC0 { cMapNode_008B4EC0 *node; cMapIt_008B4EC0() {} cMapIt_008B4EC0(const cMapIt_008B4EC0 &o) : node(o.node) {} };
struct cDbgMap_008B4EC0
{
	cDbgMap_008B4EC0 *header;
	cMapIt_008B4EC0 find(const int &k);
};
#include <vector>
struct cOutIf_008B4EC0 { virtual void v0_008B4EC0(); virtual void v1_008B4EC0(); virtual void v2_008B4EC0(); virtual void v3(const char *p, uint32_t n); virtual void v4(); virtual void v5_008B4EC0(); virtual void v6_008B4EC0(); virtual void v7_008B4EC0(); virtual void v8_008B4EC0(); virtual void v9_008B4EC0(); virtual void v10_008B4EC0(); virtual void v11_008B4EC0(); virtual void v12_008B4EC0(); virtual void v13_008B4EC0(); virtual void v14_008B4EC0(); virtual void v15_008B4EC0(int x); };

struct Obj15_008B4EC0
{
	char pad_0x00[0x3c];
	cDbgMap_008B4EC0 infoByKey;   // 0x3c
	sBp_008B4EC0 *Fn8B42C0_008B4EC0(sInfo_008B4EC0 *info, uint32_t a, uint32_t b, bool create, char *p);
	void Fn8B1B80_008B4EC0(sInfo_008B4EC0 *info, uint32_t a, uint32_t b, char *p);
	void Post8AEC60_008B4EC0(uint32_t key);
	bool fn8B4E60_008B4EC0(int key, uint32_t a, uint32_t b);
	bool SetBreakpointExists(int key, uint32_t a, uint32_t b, bool v);
	bool fn8B4F60_008B4EC0(int key, uint32_t a, uint32_t b);
	bool fn8B5000_008B4EC0(int key, uint32_t a, uint32_t b);
	bool fn8B5070_008B4EC0(int key, uint32_t a, uint32_t b, bool v);
	bool fn8B5110_008B4EC0(int key, uint32_t a, uint32_t b, cOutIf_008B4EC0 *out);
	bool fn8B51A0_008B4EC0(int key, uint32_t a, uint32_t b, uint32_t x);
};

#pragma code_seg(".text$008B4EC0")
bool Obj15_008B4EC0::SetBreakpointExists(int key, uint32_t a, uint32_t b, bool v)
{
	cDbgMap_008B4EC0 *m = &infoByKey;
	sInfo_008B4EC0 *info;
	{
		int k = key;
		cMapIt_008B4EC0 it = m->find(k);
		if (it.node == (cMapNode_008B4EC0 *)m->header)
			return false;
		info = it.node->value;
	}
	if (info)
	{
		char changed = 0;
		if (v)
			Fn8B1B80_008B4EC0(info, a, b, &changed);
		else
			Fn8B42C0_008B4EC0(info, a, b, true, &changed)->f1c = 1;
		if (changed)
			Post8AEC60_008B4EC0(key);
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg()
