typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void  FUN_00521b70(int param_1, int param_2);
void  FUN_00522540(int param_1, int param_2);
void  FUN_005226c0(int param_1, int param_2, unsigned int param_3);







/* mac: cSC4AutomataScriptSystem::ImportOccupantGroups (mac 0015dd80, fp) */



/* mac: cSC4AutomataScriptSystem::ImportKeyEffectsTable (mac 0015de90, calls) */









/* mac: cSC4AutomataScriptSystem::ImportAutomataGroups (mac 0015f59e, string) */


















#pragma code_seg(".text$005226C0")
void  FUN_005226c0(int param_1, int param_2, unsigned int param_3)
{
  if (0x10 < (param_2 - param_1) / 0x7c) {
    ((uint (*)())FUN_00522540)(param_1,param_1 + 0x7c0,param_3);
    ((uint (*)())FUN_00521b70)(param_1 + 0x7c0,param_2,0,param_3);
    return;
  }
  ((uint (*)())FUN_00522540)(param_1,param_2,param_3);
  return;
}



/* mac: cSC4AutomataScriptSystem::ImportBehaviorTable (mac 0015b978, string) */



/* mac: cSC4AutomataScriptSystem::ImportGeneratorTemplates (mac 0015c1d4, string) */



/* mac: cSC4AutomataScriptSystem::ImportAttractorTemplates (mac 0015c85e, string) */



/* mac: cSC4AutomataScriptSystem::ExecuteScripts (mac 0015fc2e, string) */



/* mac: cSC4AutomataScriptSystem::Init (mac 0015fda6, string) */



/* mac: cSC4Blimp::cSC4Blimp (mac 0049d86e, fp) */



/* mac: cSC4Blimp::GetNewDirection (mac 0049d8d2, fp) */












/* mac: cSC4CitySituationManager::sGetSuccessCount (mac 0049dd46, fp) */



/* mac: cSC4CitySituationManager::sShowCSI (mac 0049e05c, fp) */






/* mac: cSC4CitySituationManager::HandleSituationComplete (mac 0049e366, fp) */



/* mac: cSC4CitySituationManager::StartJoyride (mac 0049ea32, vtable) */






/* mac: cSC4CitySituationManager::CallTargetScriptFunction (mac 004a372a, calls) */



/* mac: cSC4CitySituationManager::UpdatePursuit (mac 004a622e, fp) */



/* mac: cSC4CitySituationManager::~cSC4CitySituationManager (mac 004a7acc, vtable) */



/* mac: cSC4CitySituationManager::EndDialog (mac 0049ee8c, fp) */






/* mac: cSC4CitySituationManager::sActivateSituation (mac 0049de00, fp) */






/* mac: cSC4CitySituationManager::InitScriptRefs (mac 0049e666, string) */



/* mac: cSC4CitySituationManager::IsSituationAvailable (mac 004a3924, vtable) */



/* mac: cSC4CitySituationManager::IsSituationAvailable (mac 004a3bcc, vtable) */


