typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void * __fastcall FUN_00645a60(int self, int _edx, void *param_2);
void __fastcall FUN_00645e90(unsigned int *param_1);
unsigned int __fastcall FUN_00646240(unsigned int self, int _edx, byte param_2);
uint FUN_005e5620();




/* mac: (anonymous_namespace)::ReadIntersectionOrderingEntries (mac 0015647a, string) */



/* mac: (anonymous_namespace)::ReadIntersectionRule (mac 00156306, string) */















/* mac: (anonymous_namespace)::cBridgeSpecializationParser::PushScope (mac 00155e6c, calls) */



/* mac: (anonymous_namespace)::cBridgeSpecializationParser::ParseBridge (mac 00155eb4, fp) */






/* mac: (anonymous_namespace)::cBridgeSpecializationParser::Parse (mac 0015604e, fp) */



/* mac: (anonymous_namespace)::ReadBridgeTypeSpecializations (mac 0015616e, fp) */



/* mac: cSC4NetworkTypeInfo::LoadBridgeTypes (mac 00156290, calls) */



/* mac: cSC4NetworkTool::AddNetworkSideLip (mac 00316260, fp) */



/* mac: cSC4NetworkTool::AddRetainingWall (mac 003163d6, fp) */



/* mac: cSC4NetworkTool::UpdateTerrainHeights (mac 00145306, fp) */



/* mac: cSC4NetworkTool::CanTilesBeSupportedOnTerrain (mac 001454d0, fp) */



/* mac: GetViewportPointIntersectionWithPlane (mac 004cf5e8, fp) */






/* mac: cSC4NetworkToolUI::Init (mac 004cf414, fp) */



/* mac: cSC4NetworkToolUI::AbortPlacement (mac 004cf784, fp) */



/* mac: cSC4NetworkToolUI::TestPlacement (mac 004cfbcc, calls) */



/* mac: cSC4NetworkToolUI::UpdateAnchorPoint (mac 004d1864, fp) */



/* mac: cSC4NetworkToolUI::UpdateIndicators (mac 004cf496, fp) */



#pragma code_seg(".text$00645A60")
void * __fastcall FUN_00645a60(int self, int _edx, void *param_2)
{
  void *_Src;
  
  _Src = (void *)((int)param_2 + 4);
  if (*(void **)(self + 4) != _Src) {
    _memmove(param_2,_Src,(int)*(void **)(self + 4) - (int)_Src);
  }
  *(int *)(self + 4) = *(int *)(self + 4) + -4;
  return param_2;
}



/* mac: cSC4NetworkToolUI::Shutdown (mac 004cf8b4, vtable) */






/* mac: cSC4NetworkToolUI::LastDragDirection (mac 004d0368, vtable) */



/* mac: std::vector<unsigned_long,std::allocator<unsigned_long>>::insert (mac 00643aba, calls) */



/* mac: cSC4NetworkToolUI::cSC4NetworkToolUI (mac 004d14f4, fp) */






/* mac: cSC4NetworkToolUI::OnMouseDownL (mac 004d0580, vtable) */






#pragma code_seg(".text$00646240")
unsigned int __fastcall FUN_00646240(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00645e90)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}


