struct G363Rec_004FAA50 { virtual void s0(); virtual void s1(); virtual void Release(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual unsigned Val(); };
struct G363Svc_004FAA50 { virtual void s0(); virtual void s1(); virtual void s2(); virtual bool Get(void *id, unsigned k, G363Rec_004FAA50 **out, int x, int y); };
extern G363Svc_004FAA50 *DAT_00b43ca8;
extern unsigned DAT_00b21bc8;
void __cdecl FUN_005fd3c0(unsigned v, unsigned k, char *out);
struct cSC4AircraftManager_004FAA50 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void d0(); virtual void d1(); virtual void d2();
	virtual void V23(unsigned a);
	char pad_0x4[0xa3c - 4];
	char flag;
	bool HandleTuningParametersChanged();
};
#pragma code_seg(".text$004FAA50")
bool cSC4AircraftManager_004FAA50::HandleTuningParametersChanged()
{
	unsigned id[3];
	G363Rec_004FAA50 *p;
	V23(DAT_00b21bc8);
	id[0] = 0x6534284a; id[1] = 0xa998d30b; id[2] = 1;
	p = 0;
	if (DAT_00b43ca8->Get(id, 0xa52160f5, &p, 0, 0)) {
		unsigned v = p->Val();
		flag = 1;
		FUN_005fd3c0(v, 0x4998c91a, &flag);
		flag--;
	}
	if (p)
		p->Release();
	return true;
}
#pragma code_seg()
