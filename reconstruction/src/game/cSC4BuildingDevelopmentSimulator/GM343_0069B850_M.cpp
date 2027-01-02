#include "cISC4App.h"
#include "cSC4BuildingDevelopmentSimulator.h"

// The static data of the class, and the functions that empty it.
struct A_0069B850 { void D_008EBA60(); };
struct B_0069B850 { void D_0047EAF0(); };
struct C_0069B850 { void D_0069B5D0(); };
struct D_0069B850 { void D_00584660(); };
struct N_0069B850 { int a; N_0069B850 *par; N_0069B850 *left; N_0069B850 *right; };
struct L_0069B850 { N_0069B850 *head; void Free_00695D10(N_0069B850 *); };
extern char DAT_00b48540;                // mbStaticInitialized
extern cISC4App *DAT_00b43c94;
extern A_0069B850 g548, gb8, gcc;        // mBuildingExemplarKeyMap, mFoundationKeyMap, mLotRetainingWallKeyMap
extern B_0069B850 g55c, g570;            // mBuildingNameMap, mExemplarNameMap
extern C_0069B850 g584;                  // mBuildingProfileMap
extern D_0069B850 g598;                  // mBuildingFamilyMap
extern L_0069B850 gac;                   // mZoneCapacityMap
extern int gb0;                          // its number of entries

#pragma code_seg(".text$0069B850")
bool cSC4BuildingDevelopmentSimulator::StaticShutdown(void *)
{
	if (DAT_00b48540) {
		DAT_00b48540 = 0;
		DAT_00b43c94->UnregisterShutdownCallbackFunction(StaticShutdown, 0);
		g548.D_008EBA60();
		g55c.D_0047EAF0();
		g570.D_0047EAF0();
		g584.D_0069B5D0();
		g598.D_00584660();
		if (gb0) {
			gac.Free_00695D10(gac.head->par);
			gac.head->left = gac.head;
			gac.head->par = 0;
			gac.head->right = gac.head;
			gb0 = 0;
		}
		gb8.D_008EBA60();
		gcc.D_008EBA60();
	}
	return true;
}
#pragma code_seg()
