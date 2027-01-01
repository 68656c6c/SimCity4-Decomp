#include "cIGZGBufferRegionExtension.h"
extern cIGZGSnapshotExtension *DAT_00b4e1f4;
struct G114D_007C2530 {
 char unknown_0x00[0x68]; int w; int h;
 bool M(int *out, int unused);
};
#pragma code_seg(".text$007C2530")
bool G114D_007C2530::M(int *out, int)
{
  if (DAT_00b4e1f4) {
    cIGZBuffer *r = DAT_00b4e1f4->CopyColorBuffer(0, 0, w, h, 0);
    *out = reinterpret_cast<int>(r);
    return r != 0;
  }
  return false;
}
#pragma code_seg()
