// flags: o1
// f13: small window-class methods (generic stand-in structs), batch c.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

#include "cRZRect.h"

struct ISl : Fill<75> { virtual uint8_t *s75() = 0; };

class IQI
{
public:
	virtual bool QI(uint32_t, void **) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

struct Obj
{
	bool fade_in_progress();
	bool Plot();
	int fn99C1E1(const cRZRect *o);
	void SetCaption(const void *s);
	bool PlotD();
	void SetCaptionD(const void *);
	void B0eb();
	bool fn9917B0(uint32_t, void **);
	uint32_t fn991950(int, int);
	bool fn991A60();
};
struct V92 : Fill<92> { virtual void s92() = 0; };
struct V113 : Fill<113> { virtual bool s113(uint32_t, void **) = 0; };
struct W23 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0;
    virtual void s23(void *) = 0; };

#pragma code_seg(".text$0099C20D")
bool Obj::fade_in_progress()
{
	bool r = false;
	uint32_t fl = FLD(uint32_t, 0xc8);
	if ((fl & 0x20) && (fl & 0x10000))
	{
		IQI *p = 0;
		uint8_t b = 0;
		if (((V113 *)this)->s113(0xe6e998fd, (void **)&p))
		{
			b = *((ISl *)p)->s75();
			p->Release();
		}
		r = b != 0;
	}
	return r;
}

#pragma code_seg(".text$0099C291")
bool Obj::Plot()
{
	if (fade_in_progress())
	{
		bool b = PlotD();
		((V92 *)this)->s92();
		return b;
	}
	((W23 *)FLD(void *, 4))->s23(this);
	return true;
}

#pragma code_seg(".text$0099C1E1")
int Obj::fn99C1E1(const cRZRect *o)
{
	if (FLD(int, 8) > o->left && FLD(int, 0) < o->right && FLD(int, 0xc) > o->top && FLD(int, 4) < o->bottom)
		return 1;
	return 0;
}

#pragma code_seg(".text$0099B4A1")
void Obj::SetCaption(const void *s)
{
	SetCaptionD(s);
	B0eb();
}

#pragma code_seg()
