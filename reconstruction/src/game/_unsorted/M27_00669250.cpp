typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_00667c50(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
void __fastcall FUN_00667d90(int *arg1);
void __fastcall FUN_00667e10(int *arg1, int _edx, int arg2, int arg3);
void  FUN_00667fc0(int arg1);
int  FUN_00668010(unsigned int *arg1);
unsigned int __fastcall FUN_00668120(int arg1, int _edx, int arg2);
void __fastcall FUN_006681d0(int *arg1, int _edx, unsigned int arg2);
void __fastcall FUN_00668220(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
unsigned int  FUN_00668570(unsigned int arg1);
int __fastcall AsIGZWin_00669250(int arg1);
void  FUN_006692d0();
void __fastcall FUN_00669640(int *arg1);
void __fastcall FUN_00669b90(int *arg1);
void __fastcall FUN_00669cb0(int *arg1);
uint  GZOnCommand_0066A9E0(int arg1, unsigned int arg2);
uint __fastcall GZOnCommand_0066B160(int *arg1, int _edx, int arg2, unsigned int arg3);
void __fastcall FUN_0066b1d0(int *arg1);
void __fastcall FUN_0066b220(int arg1, int _edx, int *arg2);
void  FUN_0066b340(int arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_0066b380(int *arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0066b440(int *arg1, int _edx, int *arg2, short *arg3);
void __fastcall FUN_0066b4a0(int *arg1, int _edx, int *arg2, int arg3, int arg4, short *arg5, int arg6);
void __fastcall FUN_0066bd70(int arg1, int _edx, int *arg2);
void __fastcall addPoint_0066CDB0(int *arg1, int _edx, short arg2, float arg3);
void __fastcall FUN_0066d1e0(int *arg1, int _edx, uint arg2);
uint  FUN_0066dce0(int arg1, unsigned int arg2);
void  FUN_0066e140(int arg1);
int __fastcall FUN_0066e2f0(int *arg1, int _edx, uint *arg2);
int * __fastcall FUN_0066e320(int *arg1);
void  FUN_0066e360(int arg1);
void  FUN_0066e3a0(unsigned int arg1, int arg2);
void  FUN_0066e3e0(unsigned int arg1, int *arg2);
unsigned int  FUN_0066e430(unsigned int arg1, int *arg2);
void __fastcall FUN_0066e4b0(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
/* WARNING: Removing unreachable block (ram,0x0066e8e0) */ void __fastcall FUN_0066e870(int *arg1);
int FUN_0066ec00(...);
unsigned int __fastcall FUN_0066ee60(unsigned int arg1, int _edx, byte arg2);
extern unsigned char DAT_00a80bf0;
extern unsigned char DAT_00aade94;
extern unsigned char DAT_00aade98;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b4690c;
extern unsigned char DAT_00b62674;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00aab530;
extern unsigned char PTR_FUN_00aab558;
extern unsigned char PTR_FUN_00aad9b4;
extern unsigned char PTR_FUN_00aad9c4;
extern unsigned char PTR_FUN_00aad9d8;
extern unsigned char PTR_FUN_00aada08;
extern unsigned char PTR_FUN_00aada20;
extern unsigned char PTR_FUN_00aada64;
extern unsigned char PTR_FUN_00aada9c;
extern unsigned char PTR_FUN_00aadab8;
extern unsigned char PTR_FUN_00aadeb0;
extern unsigned char PTR_FUN_00aadec0;
extern unsigned char PTR_FUN_00aadee8;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00aab098;
extern unsigned char PTR_PTR_00aad984;
extern unsigned char PTR_PTR_00aadd28;
extern unsigned char PTR_thunk_FUN_0099b774_00aae270;

void __fastcall FUN_00667c50(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
void __fastcall FUN_00667d90(int *arg1);
void __fastcall FUN_00667e10(int *arg1, int _edx, int arg2, int arg3);
void  FUN_00667fc0(int arg1);
int  FUN_00668010(unsigned int *arg1);
unsigned int __fastcall FUN_00668120(int arg1, int _edx, int arg2);
void __fastcall FUN_006681d0(int *arg1, int _edx, unsigned int arg2);
void __fastcall FUN_00668220(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
unsigned int  FUN_00668570(unsigned int arg1);
void  FUN_006692d0();
void __fastcall FUN_00669640(int *arg1);
void __fastcall FUN_00669b90(int *arg1);
void __fastcall FUN_00669cb0(int *arg1);
uint  GZOnCommand_0066A9E0(int arg1, unsigned int arg2);
uint __fastcall GZOnCommand_0066B160(int *arg1, int _edx, int arg2, unsigned int arg3);
void __fastcall FUN_0066b1d0(int *arg1);
void __fastcall FUN_0066b220(int arg1, int _edx, int *arg2);
void  FUN_0066b340(int arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_0066b380(int *arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0066b440(int *arg1, int _edx, int *arg2, short *arg3);
void __fastcall FUN_0066b4a0(int *arg1, int _edx, int *arg2, int arg3, int arg4, short *arg5, int arg6);
void __fastcall FUN_0066bd70(int arg1, int _edx, int *arg2);
void __fastcall addPoint_0066CDB0(int *arg1, int _edx, short arg2, float arg3);
void __fastcall FUN_0066d1e0(int *arg1, int _edx, uint arg2);
uint  FUN_0066dce0(int arg1, unsigned int arg2);
void  FUN_0066e140(int arg1);
int __fastcall FUN_0066e2f0(int *arg1, int _edx, uint *arg2);
int * __fastcall FUN_0066e320(int *arg1);
void  FUN_0066e360(int arg1);
void  FUN_0066e3a0(unsigned int arg1, int arg2);
void  FUN_0066e3e0(unsigned int arg1, int *arg2);
unsigned int  FUN_0066e430(unsigned int arg1, int *arg2);
void __fastcall FUN_0066e4b0(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
/* WARNING: Removing unreachable block (ram,0x0066e8e0) */ void __fastcall FUN_0066e870(int *arg1);

#pragma code_seg(".text$00669250")
int __fastcall AsIGZWin_00669250(int arg1)
{
  return arg1 + -0xe4;
}

#pragma code_seg(".text$0066EE60")
unsigned int __fastcall FUN_0066ee60(unsigned int arg1, int _edx, byte arg2)
{
  FUN_0066ec00();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
