//@@block 005460F0
struct IR_005460F0_005460F0 { virtual void v0_005460F0_005460F0(); virtual void v1_005460F0_005460F0(); virtual void v2(); };
struct IRP_005460F0_005460F0 { IR_005460F0_005460F0 *p; void Rel() { if (p) p->v2(); } };
struct SubA_005460F0_005460F0 { void Fa_004334b0(); };
struct SubB_005460F0_005460F0 { void Fb_00504d90(); };
struct Mgr_005460F0_005460F0 { void Free_00545410(void *p); };
extern Mgr_005460F0_005460F0 g_mgr_00b0a018_005460F0_005460F0;
struct O_005460F0_005460F0 {
	char pad_u1[0x1ec]; IRP_005460F0_005460F0 f1ec; IRP_005460F0_005460F0 f1f0; char pad_0x1f4[0x204-0x1f4]; SubB_005460F0_005460F0 b; char pad_u2[0x22c-0x204-1]; SubA_005460F0_005460F0 a;
	void Base_00513e60_005460F0_005460F0();
	O_005460F0_005460F0 *Dtor(unsigned char flags);
};
inline void O_Del_005460F0_005460F0(void *p) { if (p) g_mgr_00b0a018_005460F0_005460F0.Free_00545410(p); }
#pragma code_seg(".text$005460F0")
O_005460F0_005460F0 *O_005460F0_005460F0::Dtor(unsigned char flags)
{
    a.Fa_004334b0();
    b.Fb_00504d90();
    f1f0.Rel();
    f1ec.Rel();
    Base_00513e60_005460F0_005460F0();
    if (flags & 1)
    {
        O_Del_005460F0_005460F0(this);
    }
    return this;
}
#pragma code_seg()










