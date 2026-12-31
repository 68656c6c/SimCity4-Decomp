struct Rec_00567BF0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual unsigned Val(); };
struct Svc_00567BF0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(void *id, unsigned k, Rec_00567BF0 **out, int x, int y); };
extern Svc_00567BF0 *DAT_00b43ca8;
extern unsigned DAT_00b21bf0;
void __cdecl FUN_005fd3c0(unsigned v, unsigned k, char *out);
struct cSC4WatercraftManager_00567BF0 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual void V23(unsigned a);
	char pad_0x4[0xa3c - 4];
	char flag;
	bool HandleTuningParametersChanged();
};
#pragma code_seg(".text$00567BF0")
bool cSC4WatercraftManager_00567BF0::HandleTuningParametersChanged()
{
	unsigned id[3];
	Rec_00567BF0 *p;
	V23(DAT_00b21bf0);
	id[0] = 0x6534284a; id[1] = 0xa998d30b; id[2] = 1;
	p = 0;
	Svc_00567BF0 *s = DAT_00b43ca8;
	if (s) {
		if (s->Get(id, 0xa52160f5, &p, 0, 0)) {
			if (!p)
				return true;
			unsigned v = p->Val();
			flag = 1;
			FUN_005fd3c0(v, 0x4998c91b, &flag);
			flag--;
		}
		if (p)
			p->Release();
	}
	return true;
}
#pragma code_seg()

