#include "cIGZVariant.h"
// cSC4OccupantGroupTemplate_0051C3D0: does the occupant belong to this group (and does it pass the group's chance)?
class cRZRandom_0051C3D0 {
public:
    cRZRandom_0051C3D0(int seed);                                 // 00913A5C
    double RandomDoubleUniform();                        // 0091372E
    unsigned int state[6];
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
