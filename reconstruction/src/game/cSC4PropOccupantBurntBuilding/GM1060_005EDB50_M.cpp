struct Occ14;
struct Mgr14 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Has(Occ14*); virtual void Add(Occ14*); virtual void Remove(Occ14*); };
extern Mgr14* g_mgr14;
struct S14 {
    char unknown_0x00[0x2f]; unsigned char flags; char pad_0x30[0x34]; int* vbptr;
    void Base_SetAllFlags(unsigned);
    void SetAllFlags(unsigned f);
};
#define OCC14 (!o ? (Occ14*)0 : (Occ14*)((char*)&vbptr + vbptr[1]))
#pragma code_seg(".text$005EDB50")
void S14::SetAllFlags(unsigned f)
{
    if ((flags ^ f) & 2) {
        Mgr14* m = g_mgr14;
        char* o = (char*)this - 8;
        if (f & 2) {
            if (!m->Has(OCC14))
                m->Add(OCC14);
        } else {
            if (m->Has(OCC14))
                m->Remove(OCC14);
        }
    }
    Base_SetAllFlags(f);
}
#pragma code_seg()




