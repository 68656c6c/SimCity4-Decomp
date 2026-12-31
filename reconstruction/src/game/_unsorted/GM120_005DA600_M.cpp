struct G120_S005DA600_005DA600 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void z0(); virtual void z1(); virtual void z2(); virtual void z3();
    virtual void W(int v);
};
#pragma code_seg(".text$005DA600")
G120_S005DA600_005DA600 *__cdecl G120_Out005DA600(G120_S005DA600_005DA600 *s, const int *v)
{
    s->W(v[0]);
    s->W(v[1]);
    s->W(v[2]);
    s->W(v[3]);
    s->W(v[4]);
    s->W(v[5]);
    return s;
}
#pragma code_seg()
