#include "cSTETerrain.h"

#pragma code_seg(".text$00741E90")
bool cSTETerrain::QueryInterface(uint32_t riid, void **ppvObj)
{
  switch (riid) {
  case 1:
  case 0xab953253:
  case 0xc70bd37e:
	*ppvObj = this; AddRef(); return true;
  case 0x452294aa:
	*ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
  case 0xe4fda3d4:
	*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
  }
  return false;
}
#pragma code_seg()
