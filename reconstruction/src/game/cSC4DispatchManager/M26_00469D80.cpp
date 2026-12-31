typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int __fastcall FUN_00466950(int *arg1);
/* WARNING: Type propagation algorithm not settling */ void  ReadProperties_00466CD0();
void __fastcall FUN_00466e10(unsigned int *arg1);
void __fastcall FUN_00466ec0(int arg1);
void  FUN_004676a0(int arg1);
void  FUN_004676e0(int arg1);
void __fastcall FUN_00467720(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
void __fastcall FUN_00467a50(int *arg1);
unsigned int __fastcall FUN_004695b0(int *arg1, int _edx, uint arg2, int *arg3);
int *  FUN_004696c0(int *arg1, int *arg2, int *arg3);
void __fastcall FUN_00469740(unsigned int *arg1, int _edx, unsigned int *arg2);
int __fastcall FUN_00469760(int *arg1);
int *  FUN_00469790(int *arg1, int arg2);
int *  FUN_00469830(int *arg1, unsigned int *arg2);
int * __fastcall FUN_004698b0(int arg1, int _edx, unsigned int arg2);
unsigned int __fastcall FUN_00469be0(int arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_00469da0(int arg1, int _edx, int arg2, int arg3, int *arg4);
int __fastcall FUN_00469de0(int arg1, int _edx, int arg2);
void __fastcall FUN_00469e10(int arg1);
void __fastcall FUN_0046a020(int arg1);
bool __fastcall FUN_0046a250(int arg1, int _edx, int *arg2);
void __fastcall FUN_0046a5d0(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_0046ace0(int *arg1, int _edx, int *arg2);
unsigned char __fastcall RevokeDispatchByPylon_0046AE70(int *arg1, int _edx, int *arg2);
extern unsigned char DAT_00b07f40;
extern unsigned char DAT_00b07f44;
extern unsigned char DAT_00b07f48;
extern unsigned char DAT_00b07f4c;
extern unsigned char DAT_00b07f50;
extern unsigned char DAT_00b215e8;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43cb8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43dd0;
extern unsigned char PTR_FUN_00a87fdc;
extern unsigned char PTR_FUN_00a87ff4;
extern unsigned char PTR_FUN_00a88004;
extern unsigned char PTR_FUN_00a880e0;
extern unsigned char PTR_FUN_00a880f8;
extern unsigned char PTR_FUN_00a88108;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

int __fastcall FUN_00466950(int *arg1);
/* WARNING: Type propagation algorithm not settling */ void  ReadProperties_00466CD0();
void __fastcall FUN_00466e10(unsigned int *arg1);
void __fastcall FUN_00466ec0(int arg1);
void  FUN_004676a0(int arg1);
void  FUN_004676e0(int arg1);
void __fastcall FUN_00467720(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
void __fastcall FUN_00467a50(int *arg1);
unsigned int __fastcall FUN_004695b0(int *arg1, int _edx, uint arg2, int *arg3);
int *  FUN_004696c0(int *arg1, int *arg2, int *arg3);
void __fastcall FUN_00469740(unsigned int *arg1, int _edx, unsigned int *arg2);
int __fastcall FUN_00469760(int *arg1);
int *  FUN_00469790(int *arg1, int arg2);
int *  FUN_00469830(int *arg1, unsigned int *arg2);
int * __fastcall FUN_004698b0(int arg1, int _edx, unsigned int arg2);
unsigned int __fastcall FUN_00469be0(int arg1, int _edx, unsigned int *arg2, int arg3);
void __fastcall FUN_00469da0(int arg1, int _edx, int arg2, int arg3, int *arg4);
int __fastcall FUN_00469de0(int arg1, int _edx, int arg2);
void __fastcall FUN_00469e10(int arg1);
void __fastcall FUN_0046a020(int arg1);
bool __fastcall FUN_0046a250(int arg1, int _edx, int *arg2);
void __fastcall FUN_0046a5d0(int arg1, int _edx, int arg2);
unsigned int __fastcall FUN_0046ace0(int *arg1, int _edx, int *arg2);
unsigned char __fastcall RevokeDispatchByPylon_0046AE70(int *arg1, int _edx, int *arg2);

struct ListNode
{
  ListNode *next;
  ListNode *previous;
  int type;
};

class cSC4DispatchManager_00469D80
{
public:
  int GetDispatchCount(int type);

  char unknown_0x00[0x20];
  ListNode *dispatches;
};

#pragma code_seg(".text$00469D80")
int cSC4DispatchManager_00469D80::GetDispatchCount(int type)
{
  int count = 0;
  for (ListNode *node = dispatches->next; node != dispatches; node = node->next) {
    if (node->type == type) {
      count = count + 1;
    }
  }
  return count;
}
#pragma code_seg()
