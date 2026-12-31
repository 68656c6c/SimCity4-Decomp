#include <hash_set>
struct cIGZSerializable_8650_00448650;
struct cIGZOStream_8650_00448650 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void SetVersion(int); virtual void vfn_0x20(); virtual void SetUint32(unsigned int);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool GetError(); };
struct PtrHash_8650_00448650 { size_t operator()(cIGZSerializable_8650_00448650 *p) const { return (size_t)p >> 2; } };
typedef std::hash_set<cIGZSerializable_8650_00448650 *, PtrHash_8650_00448650> Set_8650_00448650;
bool __cdecl IsValid_5d9690_00448650(cIGZSerializable_8650_00448650 *);
bool __cdecl SC4WriteGZSerializable_00448650(cIGZOStream_8650_00448650 &, cIGZSerializable_8650_00448650 *);
struct Owner_8650_00448650 {
    char unknown_0x00[0xc0];
    Set_8650_00448650 sets[4];
    bool Write(cIGZOStream_8650_00448650 &s);
};
#pragma code_seg(".text$00448650")
bool Owner_8650_00448650::Write(cIGZOStream_8650_00448650 &s)
{
    s.SetVersion(1);
    for (int i = 0; i < 4; i++) {
        Set_8650_00448650 &set = sets[i];
        s.SetUint32(set.size());
        for (Set_8650_00448650::iterator it = set.begin(); it != set.end(); ++it) {
            cIGZSerializable_8650_00448650 *o = *it;
            if (IsValid_5d9690_00448650(o))
                SC4WriteGZSerializable_00448650(s, o);
            else
                SC4WriteGZSerializable_00448650(s, 0);
        }
    }
    return !s.GetError();
}
#pragma code_seg()

