#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned char uchar;
struct Key { unsigned a, b, c; };
struct Rec { char pad_u1[0x30]; int v30; };
struct Res { V16 V16 V4 V4 V4 virtual Rec* s44(Key*); };
struct Base4 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char s5(); };
struct Sub20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void s3(int); };
struct Occ {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual int s26(); };
struct Rnd { unsigned FUN_00913a06(unsigned); };
struct Reg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void s5(void*, unsigned); };
extern float DAT_00b21cd0[];
extern unsigned DAT_00a9b294[];
extern unsigned DAT_00a9b2a0[];
extern unsigned DAT_00a9b2ac[];
extern Rnd DAT_00b21d78;
extern Reg* DAT_00b43ccc;
struct Crew {
	V16 V4 V4 V4 V1 V1 virtual void s30(int, int);
	V64 V64 V4 V4 V4 V1 V1 V1 virtual Res* s174();
	Base4 b4;
	char pad_u2[0x18];
	Sub20 s20;
	char pad_u3[0x14];
	char a38[0x270 - 0x38];
	Occ* occ;
	float f274;
	uchar level;
	void FUN_00546d20(unsigned, void*, int, int, int, int);
	char FUN_00510360(Key*);
	char Init_005444F0();
	void FUN_00548f10();
	char Init();
};
#pragma code_seg(".text$00549890")
char Crew::Init()
{
	char r = 1;
	if (!b4.s5()) {
		Key k;
		char first;
		k.a = 0;
		k.b = 0;
		k.c = 0;
		if (occ->s26() == 5) {
			first = r;
			for (level = 0; level < 3; level++) {
				if (f274 >= DAT_00b21cd0[level])
					break;
			}
			if (level == 2)
				FUN_00546d20(kSC4MessageCrowdReactionEvent, &b4, -1, 0x40, 0, 0);
			k.a = 0x5ad0e817;
			k.b = 0xbadb57f1;
			k.c = DAT_00a9b294[level];
			FUN_00510360(&k);
			Key k2;
			k2.a = 0x5ad0e817;
			k2.b = 0xbadb57f1;
			k2.c = DAT_00a9b2a0[level];
			FUN_00510360(&k2);
		} else {
			first = 0;
			unsigned n = DAT_00b21d78.FUN_00913a06(3);
			k.a = 0x5ad0e817;
			k.b = 0xbadb57f1;
			k.c = DAT_00a9b2ac[n];
			FUN_00510360(&k);
		}
		s30(0x2000, 1);
		s30(0x4000, 1);
		if (k.c != 0) {
			Res* res = s174();
			if (res != 0) {
				Rec* rec = res->s44(&k);
				if (rec != 0)
					s20.s3(rec->v30);
			}
		}
		r = Init_005444F0();
		if (first)
			FUN_00548f10();
		if (DAT_00b43ccc != 0)
			DAT_00b43ccc->s5(a38, kSC4MessageRemoveOccupant);
	}
	return r;
}
#pragma code_seg()






