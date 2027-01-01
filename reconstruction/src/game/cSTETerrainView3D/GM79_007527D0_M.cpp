#include "cIGZIStream.h"
#include "cSTETerrainView3D.h"

extern bool DAT_00b4c741;                               // whether the grid is displayed
cIGZIStream &operator>>(cIGZIStream &stream, bool &value);   // 0x005D9FA0

#pragma code_seg(".text$007527D0")
bool cSTETerrainView3D::Read(cIGZIStream &stream)
{
    isDisplayGridFlagRead = true;
    if (!stream.GetError()) {
        uint16_t version;
        stream.GetUint16(version);
        if (version != 1) return false;
        stream >> DAT_00b4c741;
    }
    return !stream.GetError();
}
#pragma code_seg()
