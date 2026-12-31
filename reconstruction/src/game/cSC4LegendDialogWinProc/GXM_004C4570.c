typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_004c4570(unsigned int *self, int _edx, byte param_2);
void __fastcall FUN_004c6af0(int param_1);
uint FUN_005e5620();
uint FUN_0090cf63();
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a90980;







/* mac: cSC4ViewInputControlQuery::GetLandValue (mac 002081b8, calls) */






/* mac: cSC4TutorialUIWinProc::handleButtons (mac 00086e60, vtable) */



/* mac: cSC4LegendDialogWinProc::~cSC4LegendDialogWinProc (mac 00206cc6, vtable) */
#pragma code_seg(".text$004C4570")
unsigned int * __fastcall FUN_004c4570(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00a90980;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cSC4ViewInputControlQuery::cSC4ViewInputControlQuery (mac 00218546, fp) */






/* mac: cSC4ViewInputControlQuery::GetSubjectiveCrimeLevel (mac 00206dda, calls) */



/* mac: cSC4ViewInputControlQuery::GetSubjectiveTrafficLevel (mac 0020918a, calls) */



/* mac: cSC4ViewInputControlQuery::GetSubjectiveTripLength (mac 00209294, calls) */






/* mac: cSC4ViewInputControlQuery::PickQueriableOccupant (mac 0020ac16, fp) */



/* mac: cSC4ViewInputControlQuery::PickAutomaton (mac 0020acb4, fp) */



/* mac: cSC4ViewInputControlQuery::PickStoplightProp (mac 00207090, calls) */



/* mac: cSC4ViewInputControlQuery::MouseTipCallback (mac 0020f342, fp) */



/* mac: cSC4ViewInputControlQuery::CoverageRingCallback (mac 00207170, fp) */



/* mac: cSC4ViewInputControlQuery::PlayOccupantQuerySound (mac 00217008, const) */



/* mac: cSC4ViewInputControlQuery::DrawPerformanceMeter (mac 0020c23c, fp) */





















/* mac: cSC4ViewInputControlQuery::GetMayorRatingPercent (mac 0020ae60, calls) */



/* mac: cSC4ViewInputControlQuery::SetOrGetOccupantIsHistorical (mac 0020a4c2, fp) */



/* mac: cRZAutoRefCount<cSC4QueryDialogWinProc>::operator= (mac 006cd97e, fp) */



/* mac: cSC4ViewInputControlQuery::Init (mac 00218642, const) */






/* mac: cSC4ViewInputControlQuery::GetSubjectiveHospitalGrade (mac 00208c0a, calls) */









/* mac: WriteConnectionInfo (mac 0020a5f2, string) */



#pragma code_seg(".text$004C6AF0")
void __fastcall FUN_004c6af0(int param_1)
{
  *(unsigned char ***)(param_1 + 4) = &PTR_FUN_00a80810;
  if (*(int *)(param_1 + 8) != 0) {
    FUN_0090cf63(*(int *)(param_1 + 8));
  }
  return;
}





