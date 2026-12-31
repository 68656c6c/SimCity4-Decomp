typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a95e30;
extern unsigned char PTR_FUN_00a95ee8;
extern unsigned char PTR_FUN_00a96020;
extern unsigned char PTR_FUN_00a96038;
extern unsigned char PTR_FUN_00a96048;
extern unsigned char PTR_FUN_00a96058;
extern unsigned char PTR_FUN_00a960bc;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a8298c;
extern unsigned char PTR_thunk_FUN_00514f60_00a95e48;
extern unsigned char PTR_thunk_FUN_00514f60_00a95f00;

struct ControllerTemplate
{
    char unknown_0x00[0x54];
    uint maxAutomataCount;
};

class cSC4AutomataController_00517ED0
{
public:
  int IsFull();

  char unknown_0x00[0x10];
  ControllerTemplate *controllerTemplate;
  char unknown_0x14[0x34];
  uint automataCount;
};

#pragma code_seg(".text$00517ED0")
int cSC4AutomataController_00517ED0::IsFull()
{
    uint maxAutomataCount;
    if (controllerTemplate == 0)
    {
        return false;
    }
    if (maxAutomataCount = controllerTemplate->maxAutomataCount, maxAutomataCount == 0)
    {
        return false;
    }
    else
    {
        return maxAutomataCount <= automataCount;
    }
}
#pragma code_seg()

