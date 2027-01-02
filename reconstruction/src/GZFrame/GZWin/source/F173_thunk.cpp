// flags: o1
#include <stddef.h>
#include "gzcom.h"
struct cIface {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0; virtual void vfn_0x78() = 0; virtual void vfn_0x7c() = 0;
    virtual void Refresh(void *c) = 0; };
struct cF173Win
{
	virtual void v0();
	uint8_t pad[0x22c - 4];
	cIface *iface;
	void DrawGraphData(void *c);
};
#pragma code_seg(".text$009B29FC")
void cF173Win::DrawGraphData(void *c)
{
	((cIface *)((char *)this + 0x22c))->Refresh(c);
}
#pragma code_seg()
