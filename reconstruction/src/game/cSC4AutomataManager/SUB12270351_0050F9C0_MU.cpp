#include <string.h>
#include "cIGZVariant.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cISC4AutomataScriptSystem.h"
#include "cSC4AutomataManager.h"
#pragma intrinsic(memset)
class cISCProperty {
public:
    virtual void vfn_0x00_0050F9C0_0050F9C0(); virtual void vfn_0x04_0050F9C0_0050F9C0(); virtual void vfn_0x08_0050F9C0_0050F9C0(); virtual void vfn_0x0C_0050F9C0_0050F9C0(); virtual void vfn_0x10_0050F9C0_0050F9C0();
    virtual cIGZVariant *GetPropertyValue();         // +0x14
};
class cSC4OccupantGroupTemplate_0050F9C0 {
public:
    bool IsOccupantGroup(unsigned int group);        // 0051C380
    unsigned int GetSourceGroup();                   // 00505330
    unsigned int GetId() const { return id; }
    char pad_0x00[0xc];
    cSC4OccupantGroupTemplate_0050F9C0 *parent;               // +0x0c
    unsigned int id;                                 // +0x10
    char pad_0x14[0x6c - 0x14];
    unsigned int sourceGroup;                        // +0x6c
};
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, void *flags);           // 005FD570
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, unsigned int &value);   // 005FD480
bool GetPropertyValue(cISCPropertyHolder *properties, unsigned int id, bool &value);           // 005FD390
#pragma code_seg(".text$0050F9C0")
void cSC4AutomataManager::InitExemplarData(tExemplarData &data, cISCResExemplar *exemplar)
{
    cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
    data.alwaysVisible = false;
    data.field_0x38 = 0;
    data.networkMask = 0;
    data.rotationMask = 0;
    data.typeMask = 0;
    data.layerMask = 0;
    data.modelKey.instance = 0;
    data.modelKey.type = 0;
    data.modelKey.group = 0;
    data.automataGroup = defaultGroup;
    data.groupCount = 0;
    memset(data.groups, 0, sizeof(data.groups));
    GetPropertyValue(properties, 0x20, &data.name);
    cISCProperty *property = properties->GetProperty(0xaa1dd396);
    if (property)
    {
        cSC4OccupantGroupTemplate_0050F9C0 *typeTemplate = 0;
        cIGZVariant *value = property->GetPropertyValue();
        unsigned int *ids = value->RefUint32();
        unsigned char i;
        for (i = 0; i < 10; i++)
        {
            if (i >= value->GetCount())
                break;
            data.groups[data.groupCount] = ids[i];
            data.groupCount++;
        }
        data.groupCount = i;
        for (unsigned char j = 0; j < value->GetCount(); j++)
        {
            cSC4OccupantGroupTemplate_0050F9C0 *group = reinterpret_cast<cSC4OccupantGroupTemplate_0050F9C0 *>(scriptSystem->GetOccupantGroup(ids[j]));
            if (group)
            {
                // Add the parents that are not in the list yet.
                for (cSC4OccupantGroupTemplate_0050F9C0 *parent = group->parent; parent && j < 10; parent = parent->parent)
                {
                    unsigned int count = data.groupCount;
                    unsigned int k;
                    for (k = 0; k < data.groupCount; k++)
                    {
                        if (data.groups[k] == parent->GetId())
                            break;
                    }
                    if (k >= count && data.groupCount < 10)
                    {
                        data.groups[count] = parent->GetId();
                        data.groupCount++;
                    }
                }
            }
        }
        if (!GetPropertyValue(properties, 0x2c23a3a1, data.automataGroup))
        {
            // Take the last group that no other group of the list belongs to.
            for (unsigned char j = 0; j < data.groupCount; j++)
            {
                cSC4OccupantGroupTemplate_0050F9C0 *candidate = reinterpret_cast<cSC4OccupantGroupTemplate_0050F9C0 *>(scriptSystem->GetOccupantGroup(data.groups[j]));
                if (candidate)
                {
                    bool contained = false;
                    for (unsigned int k = 0; k < data.groupCount; k++)
                    {
                        if (k != j)
                        {
                            cSC4OccupantGroupTemplate_0050F9C0 *other = reinterpret_cast<cSC4OccupantGroupTemplate_0050F9C0 *>(scriptSystem->GetOccupantGroup(data.groups[k]));
                            if (other && other->IsOccupantGroup(candidate->GetId()))
                            {
                                contained = true;
                                break;
                            }
                        }
                    }
                    if (!contained)
                    {
                        data.automataGroup = candidate->GetId();
                        typeTemplate = candidate;
                    }
                }
            }
        }
        else
        {
            typeTemplate = reinterpret_cast<cSC4OccupantGroupTemplate_0050F9C0 *>(scriptSystem->GetOccupantGroup(data.automataGroup));
        }
        if (typeTemplate)
        {
            unsigned int sourceGroup = typeTemplate->sourceGroup;
            if (sourceGroup || (typeTemplate->parent && (sourceGroup = typeTemplate->parent->GetSourceGroup()) != 0))
            {
                if (sourceBuildingCounts.find(sourceGroup) == sourceBuildingCounts.end())
                    sourceBuildingCounts.insert(std::pair<const uint32_t, int32_t>(sourceGroup, 0));
            }
        }
    }
    property = properties->GetProperty(0x696e88db);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.networkMask = 0xffffffff;
                break;
            }
            data.networkMask |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.networkMask = 0xffffffff;
    }
    property = properties->GetProperty(0x296e88e9);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.rotationMask = 0xffffffff;
                break;
            }
            data.rotationMask |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.rotationMask = 0xffffffff;
    }
    property = properties->GetProperty(0x496e88f1);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] == 0)
            {
                data.typeMask = 0xffffffff;
                break;
            }
            data.typeMask |= 1 << (bits[i] - 1);
        }
    }
    else
    {
        data.typeMask = 0xffffffff;
    }
    property = properties->GetProperty(0xc973c9aa);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned char *bits = value->RefUint8();
        for (unsigned int i = 0; i < value->GetCount(); i++)
        {
            if (bits[i] != 0)
                data.layerMask |= 1 << bits[i];
        }
    }
    else
    {
        data.layerMask = 0;
    }
    property = properties->GetProperty(0x9c80416);
    if (property)
    {
        cIGZVariant *value = property->GetPropertyValue();
        unsigned int *values = value->RefUint32();
        if (value->GetCount() == 3)
        {
            data.modelKey.type = values[0];
            data.modelKey.group = values[1];
            data.modelKey.instance = values[2];
        }
    }
    GetPropertyValue(properties, 0xaa5a9633, data.alwaysVisible);
    GetPropertyValue(properties, 0x2a62d9f3, data.field_0x38);
}
#pragma code_seg()
