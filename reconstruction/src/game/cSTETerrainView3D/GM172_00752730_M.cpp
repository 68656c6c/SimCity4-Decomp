#include "cSTETerrainView3D.h"

#pragma code_seg(".text$00752730")
bool cSTETerrainView3D::QueryInterface(uint32_t riid, void **ppvObj)
{
    switch (riid) {
    case 0xc989f960:
    case 0xc9b84e10:
        *ppvObj = static_cast<cISC4ViewObject3D *>(this);
        AddRef();
        return true;
    case 0x6771477d:
        *ppvObj = static_cast<cISTETerrainView *>(this);
        AddRef();
        return true;
    case 0x452294aa:
        *ppvObj = static_cast<cIGZMessageTarget2 *>(this);
        AddRef();
        return true;
    case 0xe4fda3d4:
        *ppvObj = static_cast<cIGZSerializable *>(this);
        AddRef();
        return true;
    }
    return cRZUnknown::QueryInterface(riid, ppvObj);
}
#pragma code_seg()
