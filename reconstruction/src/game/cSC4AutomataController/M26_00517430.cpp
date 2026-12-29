typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4; typedef unsigned long long undefined8; typedef unsigned long long ulonglong; typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10;
float * __fastcall FUN_00515100(float *arg1, int _edx, float arg2);
float10 __fastcall FUN_00515180(int *arg1, int _edx, undefined4 *arg2, float arg3);
uint __fastcall FUN_00515220(int arg1, int _edx, int arg2);
int FUN_00515660(...);
int FUN_00515770(...);
int FUN_00515bd0(...);
undefined4 __fastcall FUN_00515d20(int arg1);
void __fastcall FUN_00515d50(undefined4 *arg1, int _edx, undefined4 *arg2, undefined4 *arg3);
void __fastcall FUN_00516010(int arg1);
/* WARNING: Removing unreachable block (ram,0x00516385) */ void __fastcall FUN_00516070(int arg1, int _edx, int *arg2);
undefined4 __fastcall FUN_005163d0(int *arg1, int _edx, int arg2, undefined4 arg3, undefined4 arg4);
int FUN_00516410(...);
void  ReleaseControllerList_00516800(int *arg1);
undefined4 __fastcall Shutdown_005169F0(int *arg1);
int FUN_00516b40(...);
undefined4 __fastcall Init_00516FB0(int arg1);
bool __fastcall FUN_00516fe0(int arg1);
int Shutdown_00517000(...);
void __fastcall FUN_00517010(int *arg1);
int AddControllers_00517060(...);
undefined4 __fastcall FUN_00517150(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
undefined4 __fastcall FUN_00517190(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
void __fastcall FUN_005171d0(undefined4 *arg1, int _edx, int *arg2);
void __fastcall Activate_00517240(int *arg1, int _edx, undefined4 arg2);
void __fastcall FUN_005172d0(int *arg1, int _edx, int *arg2);
int * __fastcall FUN_00517340(int *arg1);
int * __fastcall FUN_005173a0(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00517460(int arg1, int _edx, int arg2);
void  FUN_005177f0();
int FUN_00517880(...);
int FUN_00517a90(...);
int FUN_00517b70(...);
int FUN_00517d40(...);
float10 __fastcall FUN_00517e00(int arg1);
undefined4 __fastcall FUN_00517e20(int *arg1);
void __fastcall FUN_00517e70(int arg1, int _edx, uint arg2, char arg3);
undefined4 __fastcall FUN_00517ea0(int arg1);
int FUN_004b0390(...);
int FUN_0050a2a0(...);
int FUN_00515290(...);
int FUN_00516850(...);
int FUN_00516aa0(...);
int FUN_005f4250(...);
int FUN_005f4460(...);
int FUN_0090cf54(...);
int FUN_0090cf63(...);
int FUN_009133da(...);
int FUN_009134d6(...);
int FUN_009136b1(...);
int FUN_009136ca(...);
int FUN_00913a5c(...);
int FUN_009eef04(...);
extern undefined DAT_00b227cc;
extern undefined DAT_00b43cb8;
extern undefined DAT_00b43ccc;
extern undefined DAT_00b43cec;
extern undefined DAT_00b43dc8;
extern undefined PTR_FUN_00a80810;
extern undefined PTR_FUN_00a95d74;
extern undefined PTR_FUN_00a95d90;
extern undefined PTR_PTR_00a80784;

float * __fastcall FUN_00515100(float *arg1, int _edx, float arg2);
float10 __fastcall FUN_00515180(int *arg1, int _edx, undefined4 *arg2, float arg3);
uint __fastcall FUN_00515220(int arg1, int _edx, int arg2);
undefined4 __fastcall FUN_00515d20(int arg1);
void __fastcall FUN_00515d50(undefined4 *arg1, int _edx, undefined4 *arg2, undefined4 *arg3);
void __fastcall FUN_00516010(int arg1);
/* WARNING: Removing unreachable block (ram,0x00516385) */ void __fastcall FUN_00516070(int arg1, int _edx, int *arg2);
undefined4 __fastcall FUN_005163d0(int *arg1, int _edx, int arg2, undefined4 arg3, undefined4 arg4);
void  ReleaseControllerList_00516800(int *arg1);
undefined4 __fastcall Shutdown_005169F0(int *arg1);
undefined4 __fastcall Init_00516FB0(int arg1);
bool __fastcall FUN_00516fe0(int arg1);
void __fastcall FUN_00517010(int *arg1);
undefined4 __fastcall FUN_00517150(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
undefined4 __fastcall FUN_00517190(int arg1, int _edx, undefined4 arg2, undefined4 arg3);
void __fastcall FUN_005171d0(undefined4 *arg1, int _edx, int *arg2);
void __fastcall Activate_00517240(int *arg1, int _edx, undefined4 arg2);
void __fastcall FUN_005172d0(int *arg1, int _edx, int *arg2);
int * __fastcall FUN_00517340(int *arg1);
int * __fastcall FUN_005173a0(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00517460(int arg1, int _edx, int arg2);
void  FUN_005177f0();
float10 __fastcall FUN_00517e00(int arg1);
undefined4 __fastcall FUN_00517e20(int *arg1);
void __fastcall FUN_00517e70(int arg1, int _edx, uint arg2, char arg3);
undefined4 __fastcall FUN_00517ea0(int arg1);

// a string object of the program: its table of virtual functions stands first
struct TemplateName
{
  void *vtable;
  char *begin;
  char *end;
  char *capacityEnd;
  uint unknown_0x10;
};

struct ControllerTemplate
{
  char unknown_0x00[4];
  TemplateName name;
  char unknown_0x18[0x34];
  uint unknown_0x4c;
  char unknown_0x50[8];
  uint flags;
};

class cSC4AutomataController_00517430
{
public:
  void SetTemplate(ControllerTemplate *newTemplate);
  const TemplateName *GetTemplateName();
  bool CheckFlag(uint flag);

  char unknown_0x00[0x10];
  ControllerTemplate *controllerTemplate;
  char unknown_0x14[0x14];
  TemplateName name;
  char unknown_0x3c[0x4];
  uint flags;
  char unknown_0x44[0x10];
  uint unknown_0x54;
};

#pragma code_seg(".text$00517430")
void cSC4AutomataController_00517430::SetTemplate(ControllerTemplate *newTemplate)
{
  controllerTemplate = newTemplate;
  if (newTemplate != 0) {
    if (name.begin != name.end) {
      *name.begin = 0;
      name.end = name.begin;
    }
    unknown_0x54 = controllerTemplate->unknown_0x4c;
    flags = controllerTemplate->flags;
  }
}

#pragma code_seg(".text$00517DF0")
const TemplateName *cSC4AutomataController_00517430::GetTemplateName()
{
  if (controllerTemplate != 0) {
    return &controllerTemplate->name;
  }
  return &name;
}

#pragma code_seg(".text$00517E60")
bool cSC4AutomataController_00517430::CheckFlag(uint flag)
{
  return (flags & flag) != 0;
}
#pragma code_seg()
