#include "cSC4PathInfo.h"

class cSC4PathInfoFactory
{
public:
    bool CreateInstance(uint32_t classID, uint32_t interfaceID, void **outPtr);
};

#pragma code_seg(".text$00542800")
bool cSC4PathInfoFactory::CreateInstance(uint32_t classID, uint32_t interfaceID, void **outPtr)
{
    if (classID == 0x296678f7) {
        cSC4PathInfo *pathInfo = new cSC4PathInfo;
        if (pathInfo->QueryInterface(interfaceID, outPtr))
            return true;
        delete pathInfo;
    }
    *outPtr = 0;
    return false;
}
#pragma code_seg()
