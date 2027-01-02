typedef unsigned int uint32_t;

#include "cRZAutoRefCount.h"

struct sInfo_008B51A0;
struct sBp_008B51A0 { char pad[0x1c]; char f1c; };
struct cMapNode_008B51A0 { char pad[0x14]; sInfo_008B51A0 *value; };
struct cMapIt_008B51A0 { cMapNode_008B51A0 *node; cMapIt_008B51A0() {} cMapIt_008B51A0(const cMapIt_008B51A0 &o) : node(o.node) {} };
struct cDbgMap_008B51A0
{
	cDbgMap_008B51A0 *header;
	cMapIt_008B51A0 find(const int &k);
};
struct cSubIf_008B51A0 { virtual void s0_008B51A0(); virtual void s1(); virtual void s2(); virtual void s3_008B51A0(); virtual void s4_008B51A0(); virtual void s5_008B51A0(); virtual void s6_008B51A0(); virtual void s7_008B51A0(); virtual void s8_008B51A0();
	virtual bool v9(uint32_t x, int y); virtual void s10_008B51A0(); virtual void s11_008B51A0(); virtual void s12_008B51A0(); virtual void v13(uint32_t x); };
#include <vector>
struct cOutIf_008B51A0 { virtual void v0_008B51A0(); virtual void v1_008B51A0(); virtual void v2_008B51A0(); virtual void v3(const char *p, uint32_t n); virtual void v4(); virtual void v5_008B51A0(); virtual void v6_008B51A0(); virtual void v7_008B51A0(); virtual void v8_008B51A0(); virtual void v9(); virtual void v10_008B51A0(); virtual void v11_008B51A0(); virtual void v12_008B51A0(); virtual void v13(); virtual void v14_008B51A0(); virtual void v15_008B51A0(int x); };
struct sBpC_008B51A0 { char pad[0x20]; cSubIf_008B51A0 sub; };

struct Obj15_008B51A0
{
	char pad_0x00[0x3c];
	cDbgMap_008B51A0 infoByKey;   // 0x3c
	sBp_008B51A0 *Fn8B42C0_008B51A0(sInfo_008B51A0 *info, uint32_t a, uint32_t b, bool create, char *p);
	void Fn8B1B80_008B51A0(sInfo_008B51A0 *info, uint32_t a, uint32_t b, char *p);
	unsigned char Post8AEC60_008B51A0(uint32_t key);
	bool fn8B4E60_008B51A0(int key, uint32_t a, uint32_t b);
	bool fn8B4EC0_008B51A0(int key, uint32_t a, uint32_t b, bool v);
	bool fn8B4F60_008B51A0(int key, uint32_t a, uint32_t b);
	bool fn8B5000_008B51A0(int key, uint32_t a, uint32_t b);
	bool fn8B5070_008B51A0(int key, uint32_t a, uint32_t b, bool v);
	bool fn8B5110_008B51A0(int key, uint32_t a, uint32_t b, cOutIf_008B51A0 *out);
	bool SetBreakpointCondition(int key, uint32_t a, uint32_t b, uint32_t x);
};

#pragma code_seg(".text$008B51A0")
bool Obj15_008B51A0::SetBreakpointCondition(int key, uint32_t a, uint32_t b, uint32_t x)
{
    unsigned kk = key;
    cDbgMap_008B51A0 *m = &infoByKey;
    cMapIt_008B51A0 it = m->find(kk);
    if (it.node != (cMapNode_008B51A0 *)m->header)
    {
        sInfo_008B51A0 *info = it.node->value;
        if (info)
        {
            char changed = 0;
            sBpC_008B51A0 *bp = (sBpC_008B51A0 *)Fn8B42C0_008B51A0(info, a, b, true, &changed);
            if (bp && bp->sub.v9(x, 1))
            {
                bp->sub.v13(x);
            }
            else if (!changed)
                return true;
            Post8AEC60_008B51A0(kk);
            return true;
        }
    }
    return false;
}
#pragma code_seg()
