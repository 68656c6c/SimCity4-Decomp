struct G89J_O_00534400 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void V1c(unsigned short *out);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool V48(); };
struct G89J_D_00534400 { char unknown_0x00[0x1e4]; bool flag; char unknown_0x1e5[3]; char buf[4];
    bool F004fb080(G89J_O_00534400 *);
    bool Read(G89J_O_00534400 *o); };
void __cdecl F005da550_89J(G89J_O_00534400 *, char *);
#pragma code_seg(".text$00534400")
bool G89J_D_00534400::Read(G89J_O_00534400 *o)
{
    unsigned short n;
    o->V1c(&n);
    if (n > 1)
        return false;
    if (F004fb080(o)) {
        F005da550_89J(o, buf);
        flag = true;
    }
    return !o->V48();
}
#pragma code_seg()
