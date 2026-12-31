typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_0046f8d0(int *arg1);
void __fastcall FUN_0046f910(int *arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0046f9d0(int *arg1);
unsigned int  FUN_0046fab0(unsigned int arg1);
void __fastcall FUN_0046fdd0(int arg1, int _edx, int arg2);
uint __fastcall FUN_0046fe00(int arg1, int _edx, uint arg2);
void  FUN_0046fe80(unsigned int *arg1, int arg2, unsigned int *arg3);
void  FUN_0046fec0(int arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_0046ffc0(float *arg1, int _edx, float *arg2);
int * __fastcall FUN_00470010(int *arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
uint __fastcall Write_00470130(int arg1, int _edx, int *arg2);
void __fastcall FUN_00470250(int arg1, int _edx, char arg2);
unsigned char *  FUN_004702b0(unsigned char *arg1, unsigned char *arg2, unsigned char *arg3);
void  FUN_00470330(char *arg1, char *arg2, int arg3);
void  FUN_004703b0(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void  FUN_004703f0(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
char *  FUN_00470430(int arg1, int arg2, char *arg3);
void  FUN_004706e0(unsigned int *arg1, int arg2, unsigned int *arg3);
void  FUN_004707d0(unsigned char *arg1, int arg2);
char *  FUN_004708b0(int arg1, int arg2, char *arg3);
void __fastcall FUN_00470bc0(unsigned char *arg1);
unsigned int __fastcall FUN_00471170(int *arg1);
int FUN_0046fbf0(...);
extern unsigned char DAT_00b18ba8;
extern unsigned char DAT_00b21640;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b6289c;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a88344;
extern unsigned char PTR_FUN_00a88358;
extern unsigned char PTR_FUN_00a883bc;
extern unsigned char PTR_FUN_00a883d8;
extern unsigned char PTR_FUN_00a88460;
extern unsigned char PTR_PTR_00a88308;

void __fastcall FUN_0046f8d0(int *arg1);
void __fastcall FUN_0046f910(int *arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0046f9d0(int *arg1);
unsigned int  FUN_0046fab0(unsigned int arg1);
void __fastcall FUN_0046fdd0(int arg1, int _edx, int arg2);
uint __fastcall FUN_0046fe00(int arg1, int _edx, uint arg2);
void  FUN_0046fe80(unsigned int *arg1, int arg2, unsigned int *arg3);
void  FUN_0046fec0(int arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_0046ffc0(float *arg1, int _edx, float *arg2);
int * __fastcall FUN_00470010(int *arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
uint __fastcall Write_00470130(int arg1, int _edx, int *arg2);
void __fastcall FUN_00470250(int arg1, int _edx, char arg2);
unsigned char *  FUN_004702b0(unsigned char *arg1, unsigned char *arg2, unsigned char *arg3);
void  FUN_004703b0(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
char *  FUN_00470430(int arg1, int arg2, char *arg3);
void  FUN_004706e0(unsigned int *arg1, int arg2, unsigned int *arg3);
void  FUN_004707d0(unsigned char *arg1, int arg2);
char *  FUN_004708b0(int arg1, int arg2, char *arg3);
void __fastcall FUN_00470bc0(unsigned char *arg1);
unsigned int __fastcall FUN_00471170(int *arg1);

class cSC4FeatureManager_0046FD50
{
public:
  bool Init();

  char unknown_0x00[0x4];
  bool initialized;
};

#pragma code_seg(".text$0046FD50")
bool cSC4FeatureManager_0046FD50::Init()
{
  if (!initialized) {
    initialized = true;
    FUN_0046fbf0();
  }
  return true;
}

#pragma code_seg(".text$00470330")
void  FUN_00470330(char *arg1, char *arg2, int arg3)
{
  char *pc1;
  
  if (arg1 != arg2) {
    pc1 = arg1 + 0x18;
    do {
      *arg1 = *arg1 + '\x01';
      *(unsigned int *)(pc1 + -0x14) = *(unsigned int *)(arg3 + 4);
      *(unsigned int *)(pc1 + -0x10) = *(unsigned int *)(arg3 + 8);
      *(unsigned int *)(pc1 + -0xc) = *(unsigned int *)(arg3 + 0xc);
      *(unsigned int *)(pc1 + -8) = *(unsigned int *)(arg3 + 0x10);
      *(unsigned int *)(pc1 + -4) = *(unsigned int *)(arg3 + 0x14);
      *(unsigned int *)pc1 = *(unsigned int *)(arg3 + 0x18);
      *(unsigned int *)(pc1 + 4) = *(unsigned int *)(arg3 + 0x1c);
      *(unsigned int *)(pc1 + 8) = *(unsigned int *)(arg3 + 0x20);
      *(unsigned int *)(pc1 + 0xc) = *(unsigned int *)(arg3 + 0x24);
      *(unsigned int *)(pc1 + 0x10) = *(unsigned int *)(arg3 + 0x28);
      *(unsigned int *)(pc1 + 0x14) = *(unsigned int *)(arg3 + 0x2c);
      *(unsigned int *)(pc1 + 0x18) = *(unsigned int *)(arg3 + 0x30);
      *(unsigned int *)(pc1 + 0x1c) = *(unsigned int *)(arg3 + 0x34);
      pc1[-0x17] = *(char *)(arg3 + 1);
      arg1 = arg1 + 0x38;
      pc1 = pc1 + 0x38;
    } while (arg1 != arg2);
  }
  return;
}

#pragma code_seg(".text$004703F0")
void  FUN_004703f0(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 5) {
    *arg1 = *arg3;
    arg1[1] = arg3[1];
    arg1[2] = arg3[2];
    *(unsigned char *)(arg1 + 3) = *(unsigned char *)(arg3 + 3);
    arg1[4] = arg3[4];
  }
  return;
}
#pragma code_seg()
