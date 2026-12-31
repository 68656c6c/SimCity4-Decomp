#include "cRZString.h"
typedef unsigned int uint32_t;
#include <string>
#include <string.h>

#define VS5 virtual void VP(vs,__COUNTER__)();
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define VS4 VS5 VS5 VS5 VS5
#define VS16 VS4 VS4 VS4 VS4
struct Prefs49_00497820 { char unknown_0x00[0xebc]; char region[0x40]; };
struct App49_00497820 { VS16 VS16 VS4 VS5 VS5 virtual Prefs49_00497820 *GetPrefs(); };
extern App49_00497820 *g49_app_00497820;
struct Rgn49_00497820 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual cIGZString *GetName(); };
struct cSC4Nation_00497820 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual int GetRegionCount_00497820();
      virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
      virtual Rgn49_00497820 *GetRegion_00497820(int);
  bool GetIndexOfCurrentRegionSettingInPreferences(uint32_t *idx);
};
#pragma code_seg(".text$00497820")
bool cSC4Nation_00497820::GetIndexOfCurrentRegionSettingInPreferences(uint32_t *idx)
{
  const char *r = g49_app_00497820->GetPrefs()->region;
  int n = GetRegionCount_00497820();
  cRZString cur(r, 0x40);
  *idx = 0;
  size_t pos = cur.find('\0');
  if (pos != std::string::npos)
    cur.erase(pos);
  for (int i = 0; i < n; i++) {
    cRZString name(*GetRegion_00497820(i)->GetName());
    if (name.compare(0, 0x40, cur) == 0) {
      *idx = i;
      return true;
    }
  }
  return false;
}
#pragma code_seg()



