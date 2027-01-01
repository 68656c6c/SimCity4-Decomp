#include "cIGZOStream.h"
#include "cSTETerrainView3D.h"

extern bool DAT_00b4c741;                               // whether the grid is displayed
cIGZOStream &operator<<(cIGZOStream &stream, bool value);   // 0x005D9FD0

#pragma code_seg(".text$00752CD0")
bool cSTETerrainView3D::Write(cIGZOStream &stream)
{
    if (!stream.GetError()) {
        stream.SetUint16(1);
        stream << DAT_00b4c741;
    }
    return !stream.GetError();
}
#pragma code_seg()
