#include "cRZString.h"
extern void* PTR_FUN_00a80810;
extern const char* PTR_s__s_s___u_00b0dbf4;
bool DoesDirectoryExist(const cRZString&);
struct SnapCity { int m0; unsigned m4; };
struct cSC4WinSnapshotTaker {
    char unknown_0x00[0x44]; unsigned m44;
    bool AddNewGraphicForCurrentCity(SnapCity* c, unsigned n);
};
#pragma code_seg(".text$007B7990")
bool cSC4WinSnapshotTaker::AddNewGraphicForCurrentCity(SnapCity* c, unsigned n)
{
    cRZString s;
    s.Sprintf(PTR_s__s_s___u_00b0dbf4, m44, c->m4, n);
    s.push_back('\\');
    return DoesDirectoryExist(s);
}
#pragma code_seg()









