// Fullscreen/active toggle of the driver (names inferred)
typedef unsigned char u8;
typedef unsigned int u32;

struct I1C {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual u8 Get() = 0; };                       // slot 12
struct ILock { virtual void a() = 0; virtual void Lock() = 0; virtual void Unlock() = 0; };
struct IC {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual void M9() = 0; virtual void M10() = 0; virtual void p11() = 0; virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual void M15(void *r) = 0; };
struct IB {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
    virtual void M6() = 0; virtual void p7() = 0; virtual void p8() = 0; virtual void p9() = 0; virtual void p10() = 0; virtual void p11() = 0; virtual void p12() = 0; virtual void p13() = 0; virtual void p14() = 0; virtual IC *GetC() = 0; virtual void p16() = 0; virtual void p17() = 0; virtual void p18() = 0; virtual void p19() = 0; virtual void M20() = 0; };
struct IX100 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0;
    virtual void M5() = 0; };

class cGfxX2
{
public:
	void Set98E790(u8 on);
	char unknown_0x00[0x34];
	u32 mode;          // +0x34
	char pad_0x38[0xa2 - 0x38];
	u8 flag;           // +0xa2
	char pad_0xa3[0x100 - 0xa3];
	IX100 *p100;       // +0x100
};

#pragma code_seg(".text$0098E790")
void cGfxX2::Set98E790(u8 on)
{
	if (on != ((I1C *)((char *)this + 0x1c))->Get())
	{
		ILock *lk = (ILock *)((char *)this + 0x38);
		lk->Lock();
		if (mode != 1)
			p100->M5();
		if (on)
		{
			IC *c = ((IB *)((char *)p100 + 0x4c))->GetC();
			int r[2];
			c->M9();
			c->M10();
			c->M15(r);
		}
		bool wasMode2 = mode == 2;
		flag = on;
		if (!wasMode2)
		{
			((IB *)((char *)p100 + 0x4c))->M20();
			((IB *)((char *)p100 + 0x4c))->M6();
		}
		lk->Unlock();
	}
}
#pragma code_seg()
