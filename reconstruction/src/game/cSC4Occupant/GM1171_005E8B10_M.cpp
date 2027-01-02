#include "SC4MessageIDs.h"
struct cSC4Occupant_005E8B10 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void d1(); virtual void d2(); virtual void d3();
  virtual void V15(unsigned a, int b);
  char unknown_0x04[0x2b];
  unsigned char flags;
  void SetVisibility(char vis, char notify);
};
#pragma code_seg(".text$005E8B10")
void cSC4Occupant_005E8B10::SetVisibility(char vis, char notify)
{
    if (vis)
    {
        if (!(flags & 4))
        {
            flags |= 4;
            if (notify)
            {
                V15(kSC4MessageChangeOccupant, 0);
            }
        }
    }
    else
    {
        if (flags & 4)
        {
            flags &= 0xfb;
            if (notify)
            {
                V15(kSC4MessageChangeOccupant, 0);
            }
        }
    }
}
#pragma code_seg()





