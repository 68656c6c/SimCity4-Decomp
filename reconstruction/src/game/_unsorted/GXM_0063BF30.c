typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
#define NAN(x) ((x)!=(x))
bool  FUN_0063bf30(byte param_1);
unsigned int  FUN_0063bf50(byte param_1);
bool  FUN_0063bf70(byte param_1);
uint NAN;

/* mac: cSC4NetworkTool::ComputeInitialSmoothingSet (mac 00142c92, fp) */






/* mac: cSC4NetworkTool::SmoothenNetwork (mac 001444ae, fp) */



/* mac: cSC4NetworkTool::ApplyPlaneConstraintToRegularCells (mac 00143c30, fp) */



/* mac: cSC4NetworkTool::AssignEdgeMajorTypes (mac 004cb4de, fp) */



/* mac: cSC4NetworkTool::AddGroupingInfo (mac 004cc34e, fp) */















/* mac: std::vector<cSC4NetworkModelInfo,std::allocator<cSC4NetworkModelInfo>>::operator[] (mac 0067ed66, calls) */












/* mac: cSC4NetworkTool::IdentifyTunnelCells (mac 004cc4ee, fp) */



/* mac: cSC4NetworkTool::ResolveOneWayConflicts (mac 004cde90, fp) */



/* mac: cSC4NetworkTool::RemoveHighwayIntersectionPiecesFromSetOfCellsToBeSolved (mac 004ce63c, fp) */



/* mac: cSC4NetworkTool::IdentifyHighwayIntersections (mac 004ce810, fp) */



/* mac: cSC4NetworkTool::MarkHighwayIntersectionPieces (mac 004ce7ae, fp) */



/* mac: cSC4NetworkTool::PlaceNetwork (mac 004ceb36, string) */



#pragma code_seg(".text$0063BF30")
bool  FUN_0063bf30(byte param_1)
{
  int iVar1;
  
  iVar1 = _isdigit((uint)param_1);
  return iVar1 != 0;
}



#pragma code_seg(".text$0063BF50")
unsigned int  FUN_0063bf50(byte param_1)
{
  int iVar1;
  
  if (param_1 != 0x5f) {
    iVar1 = _isalnum((uint)param_1);
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}



#pragma code_seg(".text$0063BF70")
bool  FUN_0063bf70(byte param_1)
{
  int iVar1;
  
  iVar1 = _isalpha((uint)param_1);
  return iVar1 != 0;
}















/* mac: (anonymous_namespace)::NetworkNameToID (mac 00151a0c, calls) */









/* mac: __gnu_cxx::hash_map<SC4Point<unsigned_int>,cSC4NetworkTool::tMixedTypeIntxSolution,cSC4NetworkTool::MixedTypeIntxSolutionHash,std::equal_to<SC4Point<unsigned_int>>,std::allocator<cSC4NetworkTool::tMixedTypeIntxSolution>>::operator[] (mac 00687c98, calls) */









/* mac: cSC4NetworkTool::AddMultiTypeIntersectionSolution (mac 001567e2, fp) */



/* mac: (anonymous_namespace)::AddRuleOverrides (mac 00152142, string) */


