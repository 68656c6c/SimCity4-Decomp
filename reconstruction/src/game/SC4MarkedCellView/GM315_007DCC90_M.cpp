struct G315_R_007DCC90 { virtual void p0(); virtual void p1(); virtual void Release(); };
struct G315_Sub_007DCC90 { void *vt; };
extern unsigned char PTR_FUN_00abb614[], PTR_FUN_00abb5fc[];
void RZSTLFree(void *block);
void __fastcall G315_SubDtor_90d990(G315_Sub_007DCC90 *s);
struct G315_O_007DCC90 { void *vt0; G315_Sub_007DCC90 sub; unsigned pad[2]; void *f10; unsigned pad2[7]; void *f30; unsigned pad3[6]; G315_R_007DCC90 *f4c; };
#pragma code_seg(".text$007DCC90")
G315_O_007DCC90 * __fastcall G315_Dtor_007DCC90(G315_O_007DCC90 *o, int _edx, unsigned char flags)
{
    G315_Sub_007DCC90 *s = &o->sub;
    o->vt0 = PTR_FUN_00abb614;
    s->vt = PTR_FUN_00abb5fc;
    if (o->f4c) o->f4c->Release();
    if (o->f30) RZSTLFree(o->f30);
    if (o->f10) RZSTLFree(o->f10);
    G315_SubDtor_90d990(s);
    if (flags & 1) operator delete(o);
    return o;
}
#pragma code_seg()
