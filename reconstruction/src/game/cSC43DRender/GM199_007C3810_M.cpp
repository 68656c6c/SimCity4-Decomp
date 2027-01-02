#include "cIGZGDriver.h"
#include "cIGZGBufferRegionExtension.h"
extern cIGZGDriver *DAT_00b4e1ec;
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern cIGZGSnapshotExtension *DAT_00b4e1f4;
void G199A_007C2910();
void G199B_007C27A0();
#pragma code_seg(".text$007C3810")
void StaticSetGDriver(cIGZGDriver *driver)
{
  if (driver != DAT_00b4e1ec) {
    if (DAT_00b4e1ec) G199A_007C2910();
    if (driver) driver->AddRef();
    if (DAT_00b4e1ec) DAT_00b4e1ec->Release();
    DAT_00b4e1ec = driver;
    if (DAT_00b4e1f0) { DAT_00b4e1f0->Release(); DAT_00b4e1f0 = 0; }
    if (DAT_00b4e1f4) { DAT_00b4e1f4->Release(); DAT_00b4e1f4 = 0; }
    if (DAT_00b4e1ec) {
      DAT_00b4e1ec->QueryInterface(0x669565fe, reinterpret_cast<void **>(&DAT_00b4e1f0));
      DAT_00b4e1ec->QueryInterface(0xe69bfe2a, reinterpret_cast<void **>(&DAT_00b4e1f4));
      if (DAT_00b4e1ec) G199B_007C27A0();
    }
  }
}
#pragma code_seg()
