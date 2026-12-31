struct G74R_Ref_00472C70 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void Release(); };
void RZSTLFree(void *block);
struct G74R_Flora_00472C70 {
	char unknown_0x00[0x154];
	void* buf;
	char unknown_0x158[0x168 - 0x154 - 4];
	G74R_Ref_00472C70* ref; int pad3;
	int refs;
	int Release();
};
#pragma code_seg(".text$00472C70")
int G74R_Flora_00472C70::Release()
{
	if (refs > 1) return --refs;
	if (ref) {
		G74R_Ref_00472C70* r = ref;
		ref = 0;
		r->Release();
	}
	if (ref) ref->Release();
	if (buf) RZSTLFree(buf);
	operator delete(this);
	return 0;
}
#pragma code_seg()
