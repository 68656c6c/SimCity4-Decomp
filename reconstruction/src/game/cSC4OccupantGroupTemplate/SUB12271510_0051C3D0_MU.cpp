// cSC4OccupantGroupTemplate_0051C3D0: does the occupant belong to this group (and does it pass the group's chance)?
class cRZRandom_0051C3D0 {
public:
    cRZRandom_0051C3D0(int seed);                                 // 00913A5C
    double RandomDoubleUniform();                        // 0091372E
    unsigned int state[6];
};
class cIGZVariant {
public:
    virtual void vfn_0x00_0051C3D0(); virtual void vfn_0x04_0051C3D0(); virtual void vfn_0x08_0051C3D0(); virtual void vfn_0x0C_0051C3D0();
    virtual unsigned int GetCount();                     // +0x10
    virtual void vfn_0x14_0051C3D0(); virtual void vfn_0x18_0051C3D0(); virtual void vfn_0x1C_0051C3D0(); virtual void vfn_0x20_0051C3D0(); virtual void vfn_0x24_0051C3D0(); virtual void vfn_0x28_0051C3D0();
    virtual void vfn_0x2C_0051C3D0(); virtual void vfn_0x30_0051C3D0(); virtual void vfn_0x34_0051C3D0(); virtual void vfn_0x38_0051C3D0(); virtual void vfn_0x3C_0051C3D0(); virtual void vfn_0x40_0051C3D0();
    virtual void vfn_0x44_0051C3D0(); virtual void vfn_0x48_0051C3D0(); virtual void vfn_0x4C_0051C3D0(); virtual void vfn_0x50_0051C3D0(); virtual void vfn_0x54_0051C3D0(); virtual void vfn_0x58_0051C3D0();
    virtual void vfn_0x5C_0051C3D0(); virtual void vfn_0x60_0051C3D0(); virtual void vfn_0x64_0051C3D0(); virtual void vfn_0x68_0051C3D0(); virtual void vfn_0x6C_0051C3D0(); virtual void vfn_0x70_0051C3D0();
    virtual void vfn_0x74_0051C3D0(); virtual void vfn_0x78_0051C3D0(); virtual void vfn_0x7C_0051C3D0(); virtual void vfn_0x80_0051C3D0(); virtual void vfn_0x84_0051C3D0(); virtual void vfn_0x88_0051C3D0();
    virtual void vfn_0x8C_0051C3D0(); virtual void vfn_0x90_0051C3D0(); virtual void vfn_0x94_0051C3D0(); virtual void vfn_0x98_0051C3D0(); virtual void vfn_0x9C_0051C3D0(); virtual void vfn_0xA0_0051C3D0();
    virtual void vfn_0xA4_0051C3D0(); virtual void vfn_0xA8_0051C3D0(); virtual void vfn_0xAC_0051C3D0(); virtual void vfn_0xB0_0051C3D0(); virtual void vfn_0xB4_0051C3D0(); virtual void vfn_0xB8_0051C3D0();
    virtual void vfn_0xBC_0051C3D0(); virtual void vfn_0xC0_0051C3D0(); virtual void vfn_0xC4_0051C3D0(); virtual void vfn_0xC8_0051C3D0(); virtual void vfn_0xCC_0051C3D0(); virtual void vfn_0xD0_0051C3D0();
    virtual void vfn_0xD4_0051C3D0(); virtual void vfn_0xD8_0051C3D0(); virtual void vfn_0xDC_0051C3D0(); virtual void vfn_0xE0_0051C3D0(); virtual void vfn_0xE4_0051C3D0(); virtual void vfn_0xE8_0051C3D0();
    virtual void vfn_0xEC_0051C3D0(); virtual void vfn_0xF0_0051C3D0(); virtual void vfn_0xF4_0051C3D0(); virtual void vfn_0xF8_0051C3D0(); virtual void vfn_0xFC_0051C3D0(); virtual void vfn_0x100_0051C3D0();
    virtual void vfn_0x104_0051C3D0(); virtual void vfn_0x108_0051C3D0(); virtual void vfn_0x10C_0051C3D0(); virtual void vfn_0x110_0051C3D0(); virtual void vfn_0x114_0051C3D0(); virtual void vfn_0x118_0051C3D0();
    virtual void vfn_0x11C_0051C3D0(); virtual void vfn_0x120_0051C3D0(); virtual void vfn_0x124_0051C3D0(); virtual void vfn_0x128_0051C3D0(); virtual void vfn_0x12C_0051C3D0(); virtual void vfn_0x130_0051C3D0();
    virtual void vfn_0x134_0051C3D0(); virtual void vfn_0x138_0051C3D0(); virtual void vfn_0x13C_0051C3D0(); virtual void vfn_0x140_0051C3D0(); virtual void vfn_0x144_0051C3D0(); virtual void vfn_0x148_0051C3D0();
    virtual void vfn_0x14C_0051C3D0(); virtual void vfn_0x150_0051C3D0(); virtual void vfn_0x154_0051C3D0(); virtual void vfn_0x158_0051C3D0(); virtual void vfn_0x15C_0051C3D0(); virtual void vfn_0x160_0051C3D0();
    virtual void vfn_0x164_0051C3D0(); virtual void vfn_0x168_0051C3D0(); virtual void vfn_0x16C_0051C3D0(); virtual void vfn_0x170_0051C3D0(); virtual void vfn_0x174_0051C3D0(); virtual void vfn_0x178_0051C3D0();
    virtual void vfn_0x17C_0051C3D0(); virtual void vfn_0x180_0051C3D0(); virtual void vfn_0x184_0051C3D0(); virtual void vfn_0x188_0051C3D0(); virtual void vfn_0x18C_0051C3D0(); virtual void vfn_0x190_0051C3D0();
    virtual void vfn_0x194_0051C3D0(); virtual void vfn_0x198_0051C3D0();
    virtual unsigned int *RefUint32();                   // +0x19c
};
class cISCProperty_0051C3D0 {
public:
    virtual void vfn_0x00_0051C3D0(); virtual void vfn_0x04_0051C3D0(); virtual void vfn_0x08_0051C3D0(); virtual void vfn_0x0C_0051C3D0(); virtual void vfn_0x10_0051C3D0();
    virtual cIGZVariant *GetPropertyValue();             // +0x14
};
class cISCPropertyHolder_0051C3D0 {
public:
    virtual void vfn_0x00_0051C3D0(); virtual void vfn_0x04_0051C3D0(); virtual void vfn_0x08_0051C3D0(); virtual void vfn_0x0C_0051C3D0(); virtual void vfn_0x10_0051C3D0(); virtual void vfn_0x14_0051C3D0();
    virtual void vfn_0x18_0051C3D0(); virtual void vfn_0x1C_0051C3D0(); virtual void vfn_0x20_0051C3D0();
    virtual cISCProperty_0051C3D0 *GetProperty(unsigned int id);  // +0x24
};
class cISC4Occupant_0051C3D0 {
public:
    virtual void vfn_0x00_0051C3D0(); virtual void vfn_0x04_0051C3D0(); virtual void vfn_0x08_0051C3D0(); virtual void vfn_0x0C_0051C3D0(); virtual void vfn_0x10_0051C3D0(); virtual void vfn_0x14_0051C3D0();
    virtual cISCPropertyHolder_0051C3D0 *AsPropertyHolder();      // +0x18
};
class cSC4OccupantGroupTemplate_0051C3D0 {
public:
    bool IsOccupantIncluded(cISC4Occupant_0051C3D0 *occupant);    // slot 3 of the vtable at 00A96C0C

    // The group list of the occupant (property 0xaa1dd396) contains this group.
    // codegen-only: __forceinline (a plain inline body of this size becomes a call)
    __forceinline bool IsInOccupantGroup_0051C3D0(cISC4Occupant_0051C3D0 *occupant)
    {
        bool found = false;
        cISCProperty_0051C3D0 *property = occupant->AsPropertyHolder()->GetProperty(0xaa1dd396);
        if (id != 0 && property != 0)
        {
            cIGZVariant *value = property->GetPropertyValue();
            unsigned int *groups = value->RefUint32();
            for (unsigned int i = 0; i < value->GetCount(); i++)
            {
                if (groups[i] == id)
                {
                    found = true;
                    break;
                }
            }
        }
        return found;
    }

    char pad_0x00[0xc];
    cSC4OccupantGroupTemplate_0051C3D0 *parent;                   // +0x0c
    unsigned int id;                                     // +0x10
    char pad_0x14[0x2c - 0x14];
    float chance;                                        // +0x2c, 1.0f by default
};
#pragma code_seg(".text$0051C3D0")
bool cSC4OccupantGroupTemplate_0051C3D0::IsOccupantIncluded(cISC4Occupant_0051C3D0 *occupant)
{
    bool included = IsInOccupantGroup_0051C3D0(occupant);
    if (included && chance < 1.0f)
    {
        cRZRandom_0051C3D0 random(-1);
        included = random.RandomDoubleUniform() <= chance;
    }
    return included;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
