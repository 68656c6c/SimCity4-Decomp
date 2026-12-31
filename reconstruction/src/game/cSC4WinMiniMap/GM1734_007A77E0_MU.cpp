struct G24Sv_007A77E0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(void *p, int z); };
G24Sv_007A77E0 *__cdecl G24GetSv_007A77E0();
void __cdecl G24Free_007A77E0(void *p);
struct G24Mm_007A77E0 { char unknown_0x00[0xdc]; int a[5]; char flag_pad[0xfc-0xf0]; char flag; char pad_0xfd[0x114-0xfd]; void *buf; void Fa_007A77E0(); void OnCityShutdown(); };
inline void DelP_007A77E0(void *&p) { G24Free_007A77E0(p); p = 0; }
#pragma code_seg(".text$007A77E0")
void G24Mm_007A77E0::OnCityShutdown()
{
    if (flag) { Fa_007A77E0(); G24GetSv_007A77E0()->vfn_0x18(a, 0); DelP_007A77E0(buf); flag = 0; a[3] = 0; a[4] = 0; }
}
#pragma code_seg()
