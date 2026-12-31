typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_0070ea70(int self, int _edx, unsigned int param_2, char param_3);
uint FUN_0070da40();










/* mac: cSC4TractDeveloper::Grow (mac 000eb9ea, fp) */






/* mac: cSC4TrafficSimulator::UpdateStrikes (mac 00053dd2, const) */



/* mac: cSC4TrafficSimulator::FindHighwayReturnTile (mac 0005286a, fp) */



/* mac: SetTripCapacity (mac 0005295e, fp) */



/* mac: rdtsc (mac 004514e2, calls) */









#pragma code_seg(".text$0070EA70")
void __fastcall FUN_0070ea70(int self, int _edx, unsigned int param_2, char param_3)
{
  if (param_3 != '\0') {
    *(int *)(self + 0x75c) = *(int *)(self + 0x75c) + 1;
    FUN_0070da40();
    return;
  }
  if (*(int *)(self + 0x75c) != 0) {
    *(int *)(self + 0x75c) = *(int *)(self + 0x75c) + -1;
  }
  FUN_0070da40();
  return;
}



/* mac: cSC4TrafficSimulator::InvalidateIntersectionData (mac 00053554, fp) */



/* mac: cSC4TrafficSimulator::SetupTrip (mac 000531c4, fp) */



/* mac: cSC4TrafficSimulator::CompleteTripSourceCalculations (mac 0005397e, fp) */















/* mac: cSC4TrafficSimulator::GetNeighborConnection (mac 00053668, fp) */


















/* mac: std::_Rb_tree<unsigned_long,std::pair<unsigned_long_const,unsigned_long>,std::_Select1st<std::pair<unsigned_long_const,unsigned_long>>,std::less<unsigned_long>,std::allocator<std::pair<unsigned_long_const,unsigned_long>>>::_M_copy (mac 00610884, calls) */









/* mac: std::_Rb_tree<unsigned_long,std::pair<unsigned_long_const,unsigned_long>,std::_Select1st<std::pair<unsigned_long_const,unsigned_long>>,std::less<unsigned_long>,std::allocator<std::pair<unsigned_long_const,unsigned_long>>>::operator= (mac 0061097c, fp) */












/* mac: cSC4TrafficSimulator::UpdateTravelStrategies (mac 00054444, const) */

















