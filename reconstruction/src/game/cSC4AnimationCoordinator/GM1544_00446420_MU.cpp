#include <hash_set>
struct N_Occ_00446420 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool HasFlag(int); };
struct N_Hash_00446420 { unsigned operator()(N_Occ_00446420 *p) const { return (unsigned)p; } };
typedef std::hash_set<N_Occ_00446420 *, N_Hash_00446420> N_HT_00446420;
struct N_Coord_00446420 {
    char unknown_0x00[0x28]; int f28, f2c, f30, f34, f38, f3c; char pad_0x40[0x54 - 0x40]; bool f54;
    bool ShouldAnimate_00446420(N_Occ_00446420*);
    void AddToTickManager_00446420(N_Occ_00446420*, bool);
    void UpdateAnimatableOccupants(N_HT_00446420* ht, int x, int z);
};
#pragma code_seg(".text$00446420")
void N_Coord_00446420::UpdateAnimatableOccupants(N_HT_00446420* ht, int x, int z)
{
    for (N_HT_00446420::iterator it = ht->begin(); it != ht->end(); ++it)
    {
        N_Occ_00446420* o = *it;
        bool a = f54 && f28 >= f2c && x >= f30 && z >= f34 && x <= f38 && z <= f3c && ShouldAnimate_00446420(o);
        if (a != o->HasFlag(0x20))
            AddToTickManager_00446420(o, a);
    }
}
#pragma code_seg()


