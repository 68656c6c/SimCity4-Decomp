#include "cSC4DepartmentBudget.h"

#pragma code_seg(".text$006A96C0")
bool cSC4DepartmentBudget::QueryInterface(uint32_t riid, void **ppvObj)
{
 switch (riid) {
  case 0xe4fda3d4:
   *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
  case 1:
  case 0x223e2b67:
   *ppvObj = this; AddRef(); return true;
  case 0xe990bffc:
   *ppvObj = this; AddRef(); return true;
 }
 return false;
}
#pragma code_seg()
