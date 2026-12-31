#include <hash_map>
struct V_004B2830 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void x0(); virtual void x1(); virtual void x2(); virtual void s35(); };
extern V_004B2830 *DAT_00b43cec_004B2830;
struct M { char unknown_0x00[0x28]; std::hash_map<unsigned long, int> m; void Fn_004B2640_004B2830(unsigned, int *); void F(); };
#pragma code_seg(".text$004B2830")
void M::F()
{
    DAT_00b43cec_004B2830->s35();
    typedef std::hash_map<unsigned long, int>::iterator It;
    It it; for (it = m.begin(); it != m.end(); ++it)
        Fn_004B2640_004B2830((*it).first, &(*it).second);
}
#pragma code_seg()

