typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall FUN_00467a10(unsigned int *self, int _edx, int *param_2);
uint FUN_0090cf54();




/* mac: cSC4Demolition::DoDemolishOccupantEffect (mac 000ae090, const) */









/* mac: cSC4Demolition::PostMessageA (mac 000ad3f6, fp) */






/* mac: cSC4Demolition::Init (mac 000ae7ba, fp) */



/* mac: cSC4Demolition::DoMessage (mac 000ae684, fp) */















#pragma code_seg(".text$00467A10")
void __fastcall FUN_00467a10(unsigned int *self, int _edx, int *param_2)
{
  int iVar1;
  unsigned int *puVar2;
  int *piVar3;
  
  iVar1 = *(int *)*self;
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






/* mac: std::list<cISC4Occupant*,cGZAllocatorServiceSTLAllocator<cISC4Occupant*>>::push_back (mac 0060fc88, calls) */









/* mac: cSC4Demolition::DemolishOccupant (mac 000ae8fc, fp) */









/* mac: cSC4DispatchManager::BeginDispatch (mac 00187eae, fp) */



/* mac: cSC4DispatchManager::HandleAutomataEventMessage (mac 00186ff4, fp) */



/* mac: cSC4DispatchManager::InitDispatch (mac 0018752a, fp) */



/* mac: cSC4DispatchManager::Init (mac 00187342, fp) */



/* mac: cSC4DispatchManager::Shutdown (mac 0018721c, fp) */



/* mac: cSC4DispatchManager::DoMessage (mac 001878f0, fp) */



/* mac: cSC4DispatchManager::EndDispatchTool (mac 001871ec, fp) */






/* mac: cSC4DispatchManager::Dispatch (mac 0018829c, fp) */









/* mac: cSC4DispatchManager::Read (mac 00187d80, fp) */





