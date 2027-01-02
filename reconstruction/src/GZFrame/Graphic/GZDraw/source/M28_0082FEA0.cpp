typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall ClearGradient_0082C350(int arg1);
void __fastcall FUN_0082c370(int *arg1);
void __fastcall FUN_0082c3a0(int arg1, int _edx, unsigned int arg2, float arg3, float arg4, unsigned int arg5, unsigned int arg6);
void __fastcall ClearBltTiling_0082C420(int arg1);
void __fastcall FUN_0082c530(int *arg1, int _edx, unsigned int arg2, int *arg3, int *arg4);
void __fastcall FUN_0082c620(int *arg1, int _edx, unsigned int arg2, int *arg3, int *arg4, int arg5, int arg6);
void __fastcall FUN_0082c6d0(int arg1, int _edx, int *arg2);
void __fastcall FUN_0082c780(int arg1);
void __fastcall FUN_0082c7d0(int *arg1);
void __fastcall FUN_0082c830(int arg1, int _edx, int *arg2);
void __fastcall FUN_0082cae0(int *arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082cdf0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3, unsigned int arg4, uint arg5, char arg6);
int __fastcall FUN_0082cf10(int arg1);
void __fastcall FUN_0082cf40(int *arg1, int _edx, uint arg2);
void __fastcall FUN_0082cff0(int arg1);
/* WARNING: Removing unreachable block (ram,0x0082e456) */ void __fastcall FUN_0082e430(int arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e5e6) */ void __fastcall FUN_0082e5c0(int arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e766) */ void __fastcall FUN_0082e740(int arg1, int _edx, unsigned int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e8c7) */ void __fastcall FUN_0082e8a0(int arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082ea60(int *arg1, int _edx, unsigned int arg2, int arg3, int arg4);
void __fastcall FUN_0082eba0(int *arg1, int _edx, float *arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082f003) */ void __fastcall FUN_0082efe0(int *arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082f1b0(int *arg1, int _edx, unsigned int *arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082f26b) */ /* WARNING: Removing unreachable block (ram,0x0082f389) */ void __fastcall FUN_0082f240(int arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082f5d0(int *arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_0082f810(int arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_0082fc30(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
void __fastcall FUN_0082fd90(int arg1, int _edx, unsigned int *arg2);
void __fastcall SetBltTiling_0082FE70(int arg1, int _edx, unsigned int *arg2);
unsigned int __fastcall FUN_0082fed0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_0082ff70(int arg1, int _edx, int arg2, int arg3, uint *arg4);
void __fastcall Suspend_008302A0(int arg1);
void __fastcall Resume_008302C0(int arg1);
unsigned int __fastcall FUN_00831000(int arg1, int _edx, int arg2, int arg3, uint arg4);
void  FUN_008310b0(uint *arg1, int arg2, int *arg3, unsigned int arg4);
void  RenderGradient_00831100(uint *arg1, int arg2, int *arg3, int *arg4);
void  FUN_00831200(uint *arg1, int arg2, int *arg3, uint arg4, uint arg5);
void  FUN_008312d0(uint *arg1, int arg2, int *arg3, int *arg4);
extern unsigned char PTR_FUN_00ac16c8;
extern unsigned char PTR_FUN_00ac17ac;
extern unsigned char PTR_FUN_00ac17d0;
extern unsigned char PTR_FUN_00ac182c;
extern unsigned char PTR_FUN_00ac1844;
extern unsigned char PTR_FUN_00ac185c;
extern unsigned char PTR_FUN_00ac1874;
extern unsigned char PTR_FUN_00ac188c;

void __fastcall ClearGradient_0082C350(int arg1);
void __fastcall FUN_0082c370(int *arg1);
void __fastcall FUN_0082c3a0(int arg1, int _edx, unsigned int arg2, float arg3, float arg4, unsigned int arg5, unsigned int arg6);
void __fastcall ClearBltTiling_0082C420(int arg1);
void __fastcall FUN_0082c530(int *arg1, int _edx, unsigned int arg2, int *arg3, int *arg4);
void __fastcall FUN_0082c620(int *arg1, int _edx, unsigned int arg2, int *arg3, int *arg4, int arg5, int arg6);
void __fastcall FUN_0082c6d0(int arg1, int _edx, int *arg2);
void __fastcall FUN_0082c780(int arg1);
void __fastcall FUN_0082c7d0(int *arg1);
void __fastcall FUN_0082c830(int arg1, int _edx, int *arg2);
void __fastcall FUN_0082cae0(int *arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082cdf0(int *arg1, int _edx, unsigned int arg2, unsigned int *arg3, unsigned int arg4, uint arg5, char arg6);
int __fastcall FUN_0082cf10(int arg1);
void __fastcall FUN_0082cf40(int *arg1, int _edx, uint arg2);
void __fastcall FUN_0082cff0(int arg1);
/* WARNING: Removing unreachable block (ram,0x0082e456) */ void __fastcall FUN_0082e430(int arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e5e6) */ void __fastcall FUN_0082e5c0(int arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e766) */ void __fastcall FUN_0082e740(int arg1, int _edx, unsigned int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082e8c7) */ void __fastcall FUN_0082e8a0(int arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082ea60(int *arg1, int _edx, unsigned int arg2, int arg3, int arg4);
void __fastcall FUN_0082eba0(int *arg1, int _edx, float *arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082f003) */ void __fastcall FUN_0082efe0(int *arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082f1b0(int *arg1, int _edx, unsigned int *arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x0082f26b) */ /* WARNING: Removing unreachable block (ram,0x0082f389) */ void __fastcall FUN_0082f240(int arg1, int _edx, float *arg2, int arg3);
void __fastcall FUN_0082f5d0(int *arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_0082f810(int arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_0082fc30(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
void __fastcall FUN_0082fd90(int arg1, int _edx, unsigned int *arg2);
void __fastcall SetBltTiling_0082FE70(int arg1, int _edx, unsigned int *arg2);
unsigned int __fastcall FUN_0082fed0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_0082ff70(int arg1, int _edx, int arg2, int arg3, uint *arg4);
void __fastcall Suspend_008302A0(int arg1);
void __fastcall Resume_008302C0(int arg1);
unsigned int __fastcall FUN_00831000(int arg1, int _edx, int arg2, int arg3, uint arg4);
void  FUN_008310b0(uint *arg1, int arg2, int *arg3, unsigned int arg4);
void  RenderGradient_00831100(uint *arg1, int arg2, int *arg3, int *arg4);
void  FUN_00831200(uint *arg1, int arg2, int *arg3, uint arg4, uint arg5);
void  FUN_008312d0(uint *arg1, int arg2, int *arg3, int *arg4);

class cGZDrawContextRenderToBuffer_0082FEA0
{
public:
  void SetAlphaBlend(int value);

  char unknown_0x00[0x41];
  bool alphaBlend;
};

#pragma code_seg(".text$0082FEA0")
void cGZDrawContextRenderToBuffer_0082FEA0::SetAlphaBlend(int value)
{
  alphaBlend = value > 0;
}
#pragma code_seg()
