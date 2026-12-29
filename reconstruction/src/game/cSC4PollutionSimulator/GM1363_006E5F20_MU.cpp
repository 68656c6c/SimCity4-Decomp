struct G11C2v_006E5F20_006E5F20 { virtual void v0_006E5F20_006E5F20(); virtual void v1_006E5F20_006E5F20(); virtual void v2_006E5F20_006E5F20(); virtual void vfn_0xc(); virtual void Shutdown(); };
struct G11C2_006E5F20_006E5F20 : G11C2v_006E5F20_006E5F20 { char pad_u4[0x10]; int cnt; void Fin_006E5F20_006E5F20(); int Release(); };
void __cdecl G11f5e5620_006E5F20_006E5F20(G11C2_006E5F20_006E5F20*);

#pragma code_seg(".text$006E5F20")
int G11C2_006E5F20_006E5F20::Release() { if (cnt > 1) return --cnt; Shutdown(); Fin_006E5F20_006E5F20(); G11f5e5620_006E5F20_006E5F20(this); return 0; }



