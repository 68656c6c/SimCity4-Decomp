struct D {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void S1C(unsigned char a, unsigned char b, unsigned char c); };
extern D *DAT_00b43db0_004DB920;
struct C {
    char unknown_0x00[0x40]; char f40;
    bool Q_005fb190_004DB920();
    void R_004db240_004DB920();
    bool F(unsigned key, unsigned fl);
};
#pragma code_seg(".text$004DB920")
bool C::F(unsigned key, unsigned fl)
{
    if (Q_005fb190_004DB920() && f40) {
        DAT_00b43db0_004DB920->S1C((unsigned char)((fl >> 2) & 1), (unsigned char)(~(unsigned char)fl & 1), (unsigned char)((fl >> 1) & 1));
        R_004db240_004DB920();
    }
    return false;
}
#pragma code_seg()





