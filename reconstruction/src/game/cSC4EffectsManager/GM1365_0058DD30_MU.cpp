//@@block 0058DD30
#pragma intrinsic(cos, fabs)
extern "C" double cos(double); extern "C" double fabs(double);
struct G234C_0058DD30_0058DD30 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void* Cal(); };
struct G234D_0058DD30_0058DD30 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual int Day(); };
struct G234G_0058DD30_0058DD30 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual int Mode(); };
struct G234X_0058DD30_0058DD30 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void Set(int a, int b, float c); };
struct G234O_0058DD30_0058DD30 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual G234X_0058DD30_0058DD30* Get(int a); };
extern G234C_0058DD30_0058DD30* DAT_00b43d5c_0058DD30; extern G234G_0058DD30_0058DD30* DAT_00b43cec_0058DD30;
extern const float DAT_00a81228_0058DD30;
struct G234_0058DD30_0058DD30 {
	char pad_0xad[0xdbc]; int fdbc; float fdc0; float fdc4; float fdc8; int fdcc;
	G234O_0058DD30_0058DD30* Obj_00602160_0058DD30();
	void Do();
};
#pragma code_seg(".text$0058DD30")
void G234_0058DD30_0058DD30::Do()
{
	if (fdbc != -1) {
		G234O_0058DD30_0058DD30* o = Obj_00602160_0058DD30();
		if (o) {
			G234D_0058DD30_0058DD30* d = (G234D_0058DD30_0058DD30*)((G234C_0058DD30_0058DD30*)DAT_00b43d5c_0058DD30)->Cal();
			float t = (float)(unsigned)(d->Day() - 1) * (float)(1.0 / 364.0);
			if (DAT_00b43cec_0058DD30->Mode() == 2) {
				t += 0.5;
				if (t > DAT_00a81228_0058DD30) t -= DAT_00a81228_0058DD30;
			}
			float lo = fdc8; float r = lo + (fdc4 - lo) * ((cos(t * 6.2831855f) + DAT_00a81228_0058DD30) * 0.5);
			if ((float)fabs(r - fdc0) > 8.0f) {
				fdc0 = r;
				o->Get(0)->Set(fdbc, fdcc, fdc0);
			}
		}
	}
}
#pragma code_seg()





