typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_006ba280(unsigned int *self, int _edx, byte param_2);
void __fastcall FUN_006bbbc0(unsigned int *param_1);
unsigned int __fastcall FUN_006bbd40(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();
extern unsigned char PTR_FUN_00ab15dc;

/* mac: cSC4LandfillDeveloper::Init (mac 000409b2, string) */



/* mac: cSC4LandfillDeveloper::DoMessage (mac 00041662, fp) */



/* mac: cSC4LandfillZone::ShutdownZoneEffects (mac 0007dfca, fp) */



#pragma code_seg(".text$006BA280")
unsigned int * __fastcall FUN_006ba280(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00ab15dc;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cGarbageHeap::Read (mac 0007f0c4, fp) */






/* mac: cSC4LandfillZone::getLandfillTileCost (mac 0007ea0a, fp) */



/* mac: cSC4LandfillZone::LevelRect (mac 0007e484, fp) */



/* mac: cSC4LandfillZone::UpdateLandfillTile (mac 000801ce, calls) */






/* mac: cSC4LandfillZone::CalculateGarbageHeapCapacity (mac 0007e118, fp) */



/* mac: cSC4LandfillZone::AddZot (mac 0007f7b8, fp) */



/* mac: SC4CellRegion<long>::SC4CellRegion (mac 0062043c, fp) */






/* mac: cSC4LandfillZone::Init (mac 0007f660, fp) */



/* mac: cSC4LandfillZone::Shutdown (mac 0007ed9e, fp) */






/* mac: cSC4LandfillZone::RemoveZot (mac 0007e7fc, calls) */



/* mac: std::vector<cGarbageHeap,std::allocator<cGarbageHeap>>::clear (mac 0062096c, calls) */









/* mac: std::vector<cGarbageHeap,std::allocator<cGarbageHeap>>::push_back (mac 00620b30, calls) */



#pragma code_seg(".text$006BBD40")
unsigned int __fastcall FUN_006bbd40(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_006bbbc0)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4LandfillZone::cSC4LandfillZone (mac 00080988, calls) */



/* mac: cSC4LandfillZone::Read (mac 0008079c, fp) */



/* mac: cSC4LandfillZone::AddRegionToZone (mac 00080b50, fp) */









/* mac: cSC4LandfillZone::PopulateZone (mac 0007f2e6, fp) */



/* mac: matchLandfillTileRule (mac 0007df8c, const) */














