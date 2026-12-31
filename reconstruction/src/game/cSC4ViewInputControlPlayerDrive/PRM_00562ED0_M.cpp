struct D383n_00562ED0 {
    virtual void vaaaaa(); virtual void vaaaab(); virtual void vaaaba(); virtual void vaaabb();
    virtual void vaabaa(); virtual void vaabab(); virtual void vaabba(); virtual void vaabbb();
    virtual void vabaaa(); virtual void vabaab(); virtual void vababa(); virtual void vababb();
    virtual void vabbaa(); virtual void vabbab(); virtual void vabbba(); virtual void vabbbb();
    virtual void vbaaa(); virtual void vbaab(); virtual void vbaba(); virtual void vbabb();
    virtual void vbbaa(); virtual void vbbab(); virtual void vbbba(); virtual void vbbbb();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool Chk(unsigned f); };
struct W383n_00562ED0 { char unknown_0x00[0x30]; D383n_00562ED0 *d; bool F(); };
#pragma code_seg(".text$00562ED0")
bool W383n_00562ED0::F()
{
    bool r = false;
    D383n_00562ED0 * c_1 = *(D383n_00562ED0 * *)&d;
    if ((c_1) && (!c_1->Chk(0x8000000)))
    {
        if (!d->Chk(1))
        {
            r = true;
        }
    }
    return r;
}
#pragma code_seg()
