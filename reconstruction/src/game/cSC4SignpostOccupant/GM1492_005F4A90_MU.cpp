//@@block 005F4A90
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define VS1 virtual void VP(vslot,__COUNTER__)();
#define VS4 VS1 VS1 VS1 VS1
#define VS16 VS4 VS4 VS4 VS4
struct Mgr_005F4A90 { VS16 VS4 VS4 VS1 VS1 VS1 virtual bool Has(void*); virtual void Add(void*); virtual void Remove(void*); };
struct Sim_005F4A90 { VS4 VS4 VS1 VS1 virtual bool Enabled(); };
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






