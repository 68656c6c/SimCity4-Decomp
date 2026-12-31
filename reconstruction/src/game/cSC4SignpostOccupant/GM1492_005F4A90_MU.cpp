struct Mgr_005F4A90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Has(void*); virtual void Add(void*); virtual void Remove(void*); };
struct Sim_005F4A90 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Enabled(); };
extern Sim_005F4A90* DAT_00b43db8_005F4A90; extern Mgr_005F4A90* DAT_00b43dd0_005F4A90;
struct SOcc_005F4A90 { char pad_u1[0x2f]; unsigned char flags; void SetAllFlags_005E8B90_005F4A90(unsigned); void SetAllFlags(unsigned); };
__forceinline void* VBase_005F4A90(char* b, char* t) { return !b ? 0 : t + 0x64 + (*(int**)(t + 0x64))[1]; }
#pragma code_seg(".text$005F4A90")
void SOcc_005F4A90::SetAllFlags(unsigned f)
{
    unsigned d = flags ^ f;
    if (d & 2) {
        if ((f & 2) && !DAT_00b43db8_005F4A90->Enabled()) { f &= ~2u; d = flags ^ f; }
        if (d & 2) {
            Mgr_005F4A90* m = DAT_00b43dd0_005F4A90;
            char* b = (char*)this - 0xc;
            if (f & 2) {
                if (!m->Has(VBase_005F4A90(b, (char*)this))) m->Add(VBase_005F4A90(b, (char*)this));
            } else {
                if (m->Has(VBase_005F4A90(b, (char*)this))) m->Remove(VBase_005F4A90(b, (char*)this));
            }
        }
    }
    SetAllFlags_005E8B90_005F4A90(f);
}
#pragma code_seg()






