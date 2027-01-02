#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct P836j_0041D830 { V16 V16 V1 V1 V1 virtual int M8C(unsigned id); };
struct W836j_0041D830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void M5C(int v); };
struct X836j_0041D830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual W836j_0041D830 *M18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual P836j_0041D830 *M2C(); };
struct Y836j_0041D830 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual X836j_0041D830 *M0C(); };
struct R836j_0041D830 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void M1C(); };
struct S836j_0041D830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void M18(void *p, unsigned id); };
extern S836j_0041D830 *DAT_00b43ccc_0041D830;
struct This836j_0041D830 {
	virtual void v0_0041D830(); virtual void M04_0041D830(); virtual void M08_0041D830();
	char p4[8]; R836j_0041D830 *f0c; char p10[8]; Y836j_0041D830 *f18; R836j_0041D830 *f1c[7]; R836j_0041D830 *f38[7]; char f54; char p55[7]; R836j_0041D830 *f5c;
	void RemoveAll_0041d530_0041D830();
	void Hide();
};
template<class T> __forceinline void Rel836j_0041D830(T *&p) { if (p) { T *t = p; p = 0; t->Release(); } }
#pragma code_seg(".text$0041D830")
void This836j_0041D830::Hide()
{
	M04_0041D830();
	if (f5c) f5c->M1C();
	RemoveAll_0041d530_0041D830();
	W836j_0041D830 *w = f18->M0C()->M18();
	if (w) {
		P836j_0041D830 *p = f18->M0C()->M2C();
		w->M5C(p->M8C(0x6a15c767));
		w->M5C(p->M8C(0xaa15ef06));
		w->M5C(p->M8C(0x2a1d96b1));
		w->M5C((int)f18->M0C());
	}
	S836j_0041D830 *s = DAT_00b43ccc_0041D830;
	if (f54) {
		f54 = 0;
		if (s) {
			void *q = (char *)this + 4;
			s->M18(q, kSC4MessageAdvisors_AdviceRemovedAll);
			s->M18(q, kSC4MessageAdvisors_AdviceRemoved);
			s->M18(q, kSC4MessageAdvisors_AdviceAdded);
			s->M18(q, 0x426841a1);
			s->M18(q, kSC4MessageAdviseList_RemoveCommand);
		}
	}
	Rel836j_0041D830(f0c);
	Rel836j_0041D830(f18);
	Rel836j_0041D830(f5c);
	for (int i = 0; i < 7; i++) {
		Rel836j_0041D830(f1c[i]);
		Rel836j_0041D830(f38[i]);
	}
	M08_0041D830();
}
#pragma code_seg()
