#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct F24 {
	V4 V1 V1 virtual int s6(); virtual void s7(int);
	V4 V1 V1 virtual char s14(int);
	V4 V4 virtual float s23(int);
	V16 V1 V1 V1 virtual void s43(int);
	V4 V1 V1 V1 virtual void s51(int, int);
	V16 V1 V1 V1 virtual char s71(int);
};
struct Sit { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual int s4();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual char s15(int);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual int s30(); };
struct Af8 { V64 V4 virtual void s68(); };
struct CSM {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual float s13();
	char pad_u1[0x20];
	F24* f24;
	char pad_0x28[0x9f4 - 0x28];
	Sit* sit;
	char pad_0x9f8[0xa48 - 0x9f8];
	int a48, a4c, a50;
	char pad_0xa54[0xa8c - 0xa54];
	float a8c;
	char pad_0xa90[0xae4 - 0xa90];
	int ae4;
	char pad_0xae8[0xaf8 - 0xae8];
	Af8* af8;
	int FUN_0052bd30(float);
	int FUN_00529b80(float);
	int FUN_00528c70(float);
	int FUN_0052bc50(float);
	int FUN_00524cf0();
	void HandleStatusChanged(int);
	int CheckForSuccess(float dt);
};
#pragma code_seg(".text$0052C8F0")
int CSM::CheckForSuccess(float dt)
{
	int saved;
	int st = 4;
	if (sit != 0 && a4c != 0) {
		st = a48;
		if (sit->s15(2))
			st = FUN_0052bd30(dt);
		if (st == 3 && ae4 == -2) {
			switch (sit->s4()) {
			case 5:
				st = FUN_00529b80(dt);
				break;
			case 2:
				st = FUN_00528c70(dt);
				break;
			case 1:
				if (a50 != 0)
					st = FUN_0052bc50(dt);
				break;
			}
		}
		if (ae4 != -2 && f24 != 0) {
			if (sit->s15(0x20) && af8 != 0)
				af8->s68();
			saved = f24->s6();
			f24->s43(ae4);
			if (f24->s71(-1)) {
				F24 *f = f24;
				f->s43(sit->s30());
				f24->s51(1, 1);
				if (f24->s14(-1))
					st = (int)f24->s23(-1);
			}
			f24->s7(saved);
		}
		if (st == 3) {
			a8c += dt * 0.001f;
			float lim = s13();
			if (lim >= 1.0f && lim <= a8c)
				st = FUN_00524cf0();
		}
	}
	HandleStatusChanged(st);
	return st;
}
#pragma code_seg()




