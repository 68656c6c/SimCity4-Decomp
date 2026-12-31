typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
float * __fastcall FUN_00515100(float *arg1, int _edx, float arg2);
double __fastcall FUN_00515180(int *arg1, int _edx, unsigned int *arg2, float arg3);
uint __fastcall FUN_00515220(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_00515d20(int arg1);
void __fastcall FUN_00515d50(unsigned int *arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_00516010(int arg1);
/* WARNING: Removing unreachable block (ram,0x00516385) */ void __fastcall FUN_00516070(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_005163d0(int *arg1, int _edx, int arg2, unsigned int arg3, unsigned int arg4);
void  ReleaseControllerList_00516800(int *arg1);
unsigned int __fastcall Shutdown_005169F0(int *arg1);
unsigned int __fastcall Init_00516FB0(int arg1);
bool __fastcall FUN_00516fe0(int arg1);
void __fastcall FUN_00517010(int *arg1);
unsigned int __fastcall FUN_00517150(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_00517190(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005171d0(unsigned int *arg1, int _edx, int *arg2);
void __fastcall Activate_00517240(int *arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005172d0(int *arg1, int _edx, int *arg2);
int * __fastcall FUN_00517340(int *arg1);
int * __fastcall FUN_005173a0(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00517460(int arg1, int _edx, int arg2);
void  FUN_005177f0();
double __fastcall FUN_00517e00(int arg1);
unsigned int __fastcall FUN_00517e20(int *arg1);
void __fastcall FUN_00517e70(int arg1, int _edx, uint arg2, char arg3);
unsigned int __fastcall FUN_00517ea0(int arg1);
extern unsigned char DAT_00b227cc;
extern unsigned char DAT_00b43cb8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43dc8;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a95d74;
extern unsigned char PTR_FUN_00a95d90;
extern unsigned char PTR_PTR_00a80784;

float * __fastcall FUN_00515100(float *arg1, int _edx, float arg2);
double __fastcall FUN_00515180(int *arg1, int _edx, unsigned int *arg2, float arg3);
uint __fastcall FUN_00515220(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_00515d20(int arg1);
void __fastcall FUN_00515d50(unsigned int *arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_00516010(int arg1);
/* WARNING: Removing unreachable block (ram,0x00516385) */ void __fastcall FUN_00516070(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_005163d0(int *arg1, int _edx, int arg2, unsigned int arg3, unsigned int arg4);
void  ReleaseControllerList_00516800(int *arg1);
unsigned int __fastcall Shutdown_005169F0(int *arg1);
unsigned int __fastcall Init_00516FB0(int arg1);
bool __fastcall FUN_00516fe0(int arg1);
void __fastcall FUN_00517010(int *arg1);
unsigned int __fastcall FUN_00517150(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_00517190(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005171d0(unsigned int *arg1, int _edx, int *arg2);
void __fastcall Activate_00517240(int *arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005172d0(int *arg1, int _edx, int *arg2);
int * __fastcall FUN_00517340(int *arg1);
int * __fastcall FUN_005173a0(int arg1, int _edx, uint arg2, int arg3);
void __fastcall FUN_00517460(int arg1, int _edx, int arg2);
void  FUN_005177f0();
double __fastcall FUN_00517e00(int arg1);
unsigned int __fastcall FUN_00517e20(int *arg1);
void __fastcall FUN_00517e70(int arg1, int _edx, uint arg2, char arg3);
unsigned int __fastcall FUN_00517ea0(int arg1);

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
