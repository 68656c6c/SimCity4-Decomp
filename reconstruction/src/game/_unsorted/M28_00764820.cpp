typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int __fastcall FUN_00762bd0(int *arg1);
void  FUN_00762eb0();
void  FUN_00763790();
void  FUN_007637c0();
void __fastcall FUN_00764850(int arg1);
void __fastcall HideWindow_00764AD0(int arg1);
void __fastcall FUN_00764be0(int arg1);
void __fastcall FUN_00766d00(int arg1);
void __fastcall FUN_00766e10(int arg1);
void __fastcall FUN_007680d0(int arg1);
unsigned int __fastcall DoMessage_00768620(int arg1, int _edx, int *arg2);
int __fastcall FUN_00769400(int *arg1);
void __fastcall FUN_00769660(int arg1, int _edx, char arg2);
void __fastcall FUN_007696d0(int arg1);
void  FUN_00769d30();
void __fastcall FUN_00769e20(int arg1);
unsigned int __fastcall FUN_00769f70(int arg1);
unsigned int __fastcall DoWinProcMessage_0076A0C0(int arg1, int _edx, int *arg2, int *arg3);
int __fastcall FUN_0076a370(int *arg1);
uint __fastcall FUN_0076a390(int arg1, int _edx, unsigned int arg2, int *arg3);
extern unsigned char DAT_00ab4ad0;
extern unsigned char DAT_00ab4aec;
extern unsigned char DAT_00b0d8c8;
extern unsigned char DAT_00b0d8d8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43ce0;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d24;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43d90;
extern unsigned char DAT_00b43dc4;
extern unsigned char DAT_00b43dd0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab4954;
extern unsigned char PTR_FUN_00ab4968;
extern unsigned char PTR_FUN_00ab498c;
extern unsigned char PTR_FUN_00ab499c;
extern unsigned char PTR_FUN_00ab49b0;
extern unsigned char PTR_FUN_00ab49d0;
extern unsigned char PTR_FUN_00ab49e0;
extern unsigned char PTR_FUN_00ab49f4;
extern unsigned char PTR_FUN_00ab4a1c;
extern unsigned char PTR_FUN_00ab4a2c;
extern unsigned char PTR_FUN_00ab4a40;
extern unsigned char PTR_FUN_00ab4a78;
extern unsigned char PTR_FUN_00ab4a90;
extern unsigned char PTR_FUN_00ab4aa0;
extern unsigned char PTR_FUN_00ab4ab4;
extern unsigned char PTR_FUN_00ab4afc;
extern unsigned char PTR_FUN_00ab4b18;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a83524;

int __fastcall FUN_00762bd0(int *arg1);
void  FUN_00762eb0();
void  FUN_00763790();
void  FUN_007637c0();
void __fastcall FUN_00764850(int arg1);
void __fastcall HideWindow_00764AD0(int arg1);
void __fastcall FUN_00764be0(int arg1);
void __fastcall FUN_00766d00(int arg1);
void __fastcall FUN_00766e10(int arg1);
void __fastcall FUN_007680d0(int arg1);
unsigned int __fastcall DoMessage_00768620(int arg1, int _edx, int *arg2);
int __fastcall FUN_00769400(int *arg1);
void __fastcall FUN_00769660(int arg1, int _edx, char arg2);
void __fastcall FUN_007696d0(int arg1);
void  FUN_00769d30();
void __fastcall FUN_00769e20(int arg1);
unsigned int __fastcall FUN_00769f70(int arg1);
unsigned int __fastcall DoWinProcMessage_0076A0C0(int arg1, int _edx, int *arg2, int *arg3);
int __fastcall FUN_0076a370(int *arg1);
uint __fastcall FUN_0076a390(int arg1, int _edx, unsigned int arg2, int *arg3);

class cSC4BudgetUIWinProc_00764820
{
public:
  bool IsVisible();
  void Update();

  char unknown_0x000[0x19d];
  bool visible;
  bool needsUpdate;
};

#pragma code_seg(".text$00764820")
bool cSC4BudgetUIWinProc_00764820::IsVisible()
{
  return visible;
}

#pragma code_seg(".text$00764830")
void cSC4BudgetUIWinProc_00764820::Update()
{
  if (visible) {
    needsUpdate = true;
  }
}
#pragma code_seg()
