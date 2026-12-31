typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall KillKeyboardScrolling_007E7F90(int param_1);
void __fastcall FUN_007e98c0(int *self, int _edx, int *param_2);
uint FUN_007e6c60();
uint FUN_0090cf54();










/* mac: cSC4View3DWin::GetCurrentViewFilterInfo (mac 0051c46e, vtable) */



/* mac: cSC4View3DWin::PickOccupant (mac 0051c55e, vtable) */



/* mac: cSC4View3DWin::InvokeSecondaryMenu (mac 0051d450, fp) */



/* mac: cSC4View3DWin::InvokeTertiaryMenu (mac 0051d594, fp) */



/* mac: cSC4View3DWin::ChangeTerrainType (mac 0051dc60, fp) */



/* mac: cSC4ToolTipManager::QueryInterface (mac 0051ce5c, vtable) */



/* mac: cSC4ToolTipManager::static_tip_timer_callback (mac 0051cea6, fp) */



/* mac: cSC4View3DWin::SetCurrentViewFilterInfo (mac 0051d9fa, vtable) */



/* mac: cSC4View3DWin::SetCurrentViewLevelInfo (mac 0051db50, const) */






/* mac: cSC4View3DWin::DoBudgetFailure (mac 0051d6d8, const) */



/* mac: cSC4View3DWin::UpdateAmbientLightLevel (mac 0051e134, fp) */



/* mac: cSC4View3DWin::DoDayNightMenu (mac 0051e298, fp) */



/* mac: cSC4View3DWin::InvokeSecondaryMenu (mac 00520ae4, fp) */



/* mac: cSC4View3DWin::RunGlobalTerrainTool (mac 0051dce4, fp) */



/* mac: cSC4View3DWin::HideMissionStatusPanel (mac 0051d28a, vtable) */



/* mac: cSC4ToolTipManager::Init (mac 0051d75e, const) */



/* mac: cSC4View3DWin::KillKeyboardScrolling (mac 0051f258, vtable) */
#pragma code_seg(".text$007E7F90")
void __fastcall KillKeyboardScrolling_007E7F90(int param_1)
{
  *(unsigned int *)(param_1 + 0x348) = 0;
  *(unsigned int *)(param_1 + 0x34c) = 0;
  FUN_007e6c60();
  return;
}



/* mac: cSC4View3DWin::RemovePersistentViewInputControl (mac 0051ea1e, vtable) */



/* mac: cSC4View3DWin::SendViewInputControlChangeMessage (mac 0051e332, fp) */



/* mac: cSC4View3DWin::GZOnMouseUpL (mac 0052937e, fp) */






/* mac: cSC4View3DWin::UpdateMayorRatingBar (mac 00524554, const) */



/* mac: cSC4View3DWin::CursorTextChanged (mac 00520656, fp) */



/* mac: cSC4View3DWin::ObliterateCity (mac 00523c10, const) */



/* mac: cSC4ToolTipManager::cSC4ToolTipManager (mac 00524cfa, fp) */



/* mac: cSC4View3DWin::DoPreCityShutdown (mac 00520620, fp) */



/* mac: cSC4View3DWin::GZOnMouseMove (mac 005297fe, fp) */



/* mac: cSC4View3DWin::GZOnMouseExit (mac 00529c5e, fp) */



/* mac: std::vector<cSC4RenderProperty<bool>,std::allocator<cSC4RenderProperty<bool>>>::operator[] (mac 005eef6a, calls) */



/* mac: cSC4ToolTipManager::Release (mac 00524e40, vtable) */



/* mac: std::list<cRZAutoRefCount<cISC4Advice>,std::allocator<cRZAutoRefCount<cISC4Advice>>>::clear (mac 006cb470, calls) */
#pragma code_seg(".text$007E98C0")
void __fastcall FUN_007e98c0(int *self, int _edx, int *param_2)
{
  int iVar1;
  unsigned int *puVar2;
  int *piVar3;
  
  iVar1 = *self;
  piVar3 = (int *)FUN_0090cf54(0xc);
  if (piVar3 + 2 != (int *)0x0) {
    param_2 = (int *)*param_2;
    piVar3[2] = (int)param_2;
    if (param_2 != (int *)0x0) {
      (**(code **)(*param_2 + 4))();
    }
  }
  puVar2 = *(unsigned int **)(iVar1 + 4);
  *piVar3 = iVar1;
  piVar3[1] = (int)puVar2;
  *puVar2 = piVar3;
  *(int **)(iVar1 + 4) = piVar3;
  return;
}



/* mac: cSC4View3DWin::Init (mac 0051f27c, string) */



/* mac: cSC4View3DWin::InvokeDisaster (mac 00521612, const) */


