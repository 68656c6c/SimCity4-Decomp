// flags: o1
#include "cIGZFramework.h"
#include "cGZWinListBox.h"
// More cHW_009BD278 (HTML window) methods; this-relative offsets are those of the original object (names inferred).

struct sz;

struct IfWinS_009BD278
{
	virtual void g0_009BD278();
	virtual void g1_009BD278();
	virtual void g2_009BD278();
	virtual void g3_009BD278();
	virtual void g4_009BD278();
	virtual void g5_009BD278();
	virtual void g6_009BD278();
	virtual void g7_009BD278();
	virtual void g8_009BD278();
	virtual void g9_009BD278();
	virtual void g10_009BD278();
	virtual void g11_009BD278();
	virtual void g12_009BD278();
	virtual void g13_009BD278();
	virtual void g14_009BD278();
	virtual void g15_009BD278();
	virtual void g16_009BD278();
	virtual void g17_009BD278();
	virtual void g18_009BD278();
	virtual void g19_009BD278();
	virtual void g20_009BD278();
	virtual void g21_009BD278();
	virtual void g22_009BD278();
	virtual void g23_009BD278();
	virtual void g24_009BD278();
	virtual void g25_009BD278();
	virtual void g26_009BD278();
	virtual void g27_009BD278();
	virtual void g28_009BD278();
	virtual void g29_009BD278();
	virtual void g30_009BD278();
	virtual void g31_009BD278();
	virtual void g32_009BD278();
	virtual void g33_009BD278();
	virtual void g34_009BD278();
	virtual void g35_009BD278();
	virtual void g36_009BD278();
	virtual void g37_009BD278();
	virtual void g38_009BD278();
	virtual void g39_009BD278();
	virtual void g40_009BD278();
	virtual int w();
	virtual int h();
	virtual void g43_009BD278();
	virtual void g44_009BD278();
	virtual void g45_009BD278();
	virtual void g46_009BD278();
	virtual void g47_009BD278();
	virtual void g48_009BD278();
	virtual void g49_009BD278();
	virtual void g50_009BD278();
	virtual void g51_009BD278();
	virtual void g52_009BD278();
	virtual void g53_009BD278();
	virtual void g54_009BD278();
	virtual void setrect_009BD278(int,int,int,int);
	virtual void g56_009BD278();
	virtual void g57_009BD278();
	virtual void g58_009BD278();
	virtual void g59_009BD278();
	virtual void g60_009BD278();
	virtual void g61_009BD278();
	virtual void g62_009BD278();
	virtual int getid_009BD278();
};
struct IfObjP_009BD278
{
	virtual void g0_009BD278();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void g3_009BD278();
	virtual void g4_009BD278();
	virtual void g5_009BD278();
	virtual void g6_009BD278();
	virtual void g7_009BD278();
	virtual void g8_009BD278();
	virtual void g9_009BD278();
	virtual void g10_009BD278();
	virtual void g11_009BD278();
	virtual void* v30();
};
struct IfScroll_009BD278
{
	virtual void g0_009BD278();
	virtual void g1_009BD278();
	virtual void g2_009BD278();
	virtual IfWinS_009BD278* win();
	virtual void g4_009BD278();
	virtual void setpos_009BD278(int);
	virtual int getpos_009BD278();
	virtual void setrange_009BD278(int,int);
	virtual void g8_009BD278();
	virtual void g9_009BD278();
	virtual void g10_009BD278();
	virtual void g11_009BD278();
	virtual void g12_009BD278();
	virtual void g13_009BD278();
	virtual void g14_009BD278();
	virtual void setpage_009BD278(int,int);
	virtual void g16_009BD278();
	virtual void v44(void*,IfObjP_009BD278*,int);
};
struct SP_009BD278 { IfObjP_009BD278 *p; __forceinline void Set(IfObjP_009BD278 *q) { if (q) q->AddRef(); if (p) p->Release(); p = q; } };
template <class T> inline const T &mn_009BD278(const T &a, const T &b) { return a < b ? a : b; }
template <class T> inline const T &mx_009BD278(const T &a, const T &b) { return a > b ? a : b; }
struct SV_009BD278
{
	virtual void g0_009BD278();
	virtual void g1_009BD278();
	virtual void g2_009BD278();
	virtual void g3_009BD278();
	virtual void g4_009BD278();
	virtual void g5_009BD278();
	virtual void get24_009BD278(int*,int*);
	virtual void setpos2_009BD278(int,int);
	virtual void g8_009BD278();
	virtual void g9_009BD278();
	virtual void getsz_009BD278(sz*);
	virtual void g11_009BD278();
	virtual void g12_009BD278();
	virtual void g13_009BD278();
	virtual void g14_009BD278();
	virtual void g15_009BD278();
	virtual void g16_009BD278();
	virtual void g17_009BD278();
	virtual void g18_009BD278();
	virtual void g19_009BD278();
	virtual void g20_009BD278();
	virtual void g21_009BD278();
	virtual void g22_009BD278();
	virtual void g23_009BD278();
	virtual void g24_009BD278();
	virtual void g25_009BD278();
	virtual void g26_009BD278();
	virtual void g27_009BD278();
	virtual void v70_009BD278(int);
};
struct sDims_009BD278 { char unknown_0x00[0x14]; int w14, h18; };
struct sObjR_009BD278 { char unknown_0x00[9]; bool b9; char unknown_0x0a[2]; int l, t, r, b; };
struct IfM148_009BD278
{
	virtual void g0_009BD278();
	virtual void g1_009BD278();
	virtual void g2_009BD278();
	virtual void g3_009BD278();
	virtual void g4_009BD278();
	virtual void g5_009BD278();
	virtual void g6_009BD278();
	virtual void g7_009BD278();
	virtual void g8_009BD278();
	virtual void g9_009BD278();
	virtual void g10_009BD278();
	virtual void g11_009BD278();
	virtual sDims_009BD278* dims_009BD278();
	virtual sObjR_009BD278* get34_009BD278(int);
	virtual bool b38_009BD278();
	virtual void v3c_009BD278(int);
};
#include "cRZRect.h"

struct sz { int w, h; bool Eq_009BD278(const sz *o); };   // 0x00798070
struct cSysSrv_009BD278
{
	void *p;
	cSysSrv_009BD278();
};

struct cSlowB_009BD278
{
	char unknown_0x00[0x20];
	cRZRect rc24;
	char unknown_0x30[0x3C];
	IfM148_009BD278* m70;
	char unknown_0x70[0x88];
	IfScroll_009BD278* mcc;
	IfScroll_009BD278* md0;
	SP_009BD278 md4;
	SP_009BD278 md8;
	cRZRect rcDC;
	cRZRect rcEC;
};
struct cSubSB_009BD278 : SV_009BD278, cSlowB_009BD278
{
	bool SetScrollBarImageVertical(IfObjP_009BD278 *obj, cRZRect *r);
	bool SetScrollBarImageHorizontal(IfObjP_009BD278 *obj, cRZRect *r);
};
#pragma code_seg(".text$009BD278")
bool cSubSB_009BD278::SetScrollBarImageVertical(IfObjP_009BD278 *obj, cRZRect *r)
{
	if (obj)
		obj->AddRef();
	IfObjP_009BD278 **pp = &md4.p;
	if (*pp)
		(*pp)->Release();
	*pp = obj;
	rcDC = *r;
	if (obj)
	{
		if (mcc)
		{
			if (rcDC.IsEmpty())
				mcc->v44(obj->v30(), obj, 0);
			else
				mcc->v44(&rcDC, obj, 0);
		}
	}
	return true;
}

#pragma code_seg(".text$009BD2F9")
bool cSubSB_009BD278::SetScrollBarImageHorizontal(IfObjP_009BD278 *obj, cRZRect *r)
{
	if (obj)
		obj->AddRef();
	IfObjP_009BD278 **pp = &md8.p;
	if (*pp)
		(*pp)->Release();
	*pp = obj;
	rcEC = *r;
	if (obj && md0)
	{
		if (rcEC.IsEmpty())
			md0->v44(obj->v30(), obj, 0);
		else
			md0->v44(&rcEC, obj, 0);
	}
	return true;
}

#pragma code_seg()
