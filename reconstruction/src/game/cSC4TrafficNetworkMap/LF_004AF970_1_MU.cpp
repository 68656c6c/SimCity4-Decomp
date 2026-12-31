extern float DAT_00a8fdf0_004AF970;
extern float DAT_00a8fdf4_004AF970;
struct G363B_004AF970 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void c0_004AF970();
	virtual int V_004AF970(int x, int z);
	int F(const float *p);
};
#define G363FLR_004AF970(dst, v) { float xs = (v) * 0.0625f; float t = (xs - 0.5f) + DAT_00a8fdf4_004AF970; int i = *(int *)&t + 0xb4c00000; if (xs == (float)(i + 1)) i = i + 1; dst = i; }
#pragma code_seg(".text$004AF970")
int G363B_004AF970::F(const float *p)
{
	int r = 0;
	if (p) {
		int ix, iz;
		G363FLR_004AF970(ix, p[0]);
		G363FLR_004AF970(iz, p[2]);
		r = V_004AF970(ix, iz);
	}
	return r;
}
#pragma code_seg()
