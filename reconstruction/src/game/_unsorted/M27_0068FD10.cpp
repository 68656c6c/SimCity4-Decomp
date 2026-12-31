typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned long long  FUN_0068fd40();
double __fastcall FUN_0068fd50(int arg1, int _edx, int arg2);
void __fastcall SetTaxRate_0068FD70(int arg1, int _edx, int arg2, unsigned int arg3);
void __fastcall FUN_0068fe80(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0068fef0(int arg1);
void  FUN_00690090(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
int __fastcall FUN_006900c0(int *arg1);
void __fastcall FUN_006900f0(int arg1);
void __fastcall FUN_00690140(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_00690200(int *arg1, int _edx, uint arg2, int arg3);
void  FUN_006903a0(int arg1);
void  FUN_006903e0(int arg1, int arg2, unsigned int *arg3);
void  FUN_00690420(unsigned int *arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_00690450(int arg1);
void __fastcall FUN_00690490(int arg1);
void __fastcall FUN_006904c0(int arg1);
void __fastcall FUN_00690500(int arg1);
bool __fastcall FUN_00690530(int arg1, int _edx, int *arg2);
longlong __fastcall GetTotalMonthlyExpense_00690990(int arg1);
longlong __fastcall FUN_00690a30(int *arg1);
void  FUN_00691030(int *arg1);
void  FUN_00691050(int *arg1, uint arg2, unsigned int arg3);
void  ChangeBudgetItemCost_00691100(int *arg1, uint arg2, unsigned int arg3, unsigned int arg4);
void  CopyBudgetItemProperties_006911D0(unsigned int arg1, int *arg2);
void __fastcall FUN_006915e0(int *arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int arg4, unsigned int *arg5, char arg6);
unsigned int  FUN_006937b0(uint arg1, int *arg2);
unsigned int *  FUN_00693df0(unsigned int *arg1, int arg2, unsigned int *arg3);
unsigned int  FUN_00694240();
unsigned int  FUN_00695260(byte arg1);
unsigned int  FUN_00695280();
unsigned int __fastcall FUN_00695290(int *arg1, int _edx, uint arg2, int *arg3);
uint  FUN_00695340(int arg1, int arg2);
bool  FUN_00695390(int arg1, int arg2);
void __fastcall FUN_00695570(int *arg1, int _edx, int arg2);
void __fastcall FUN_00695610(int arg1, int _edx, unsigned int arg2, int *arg3);
void __fastcall FUN_006956a0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall FUN_00695740(int arg1, int _edx, int *arg2);
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d3c;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43d8c;
extern unsigned char DAT_00b43dc0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab08e0;
extern unsigned char PTR_FUN_00ab08f8;
extern unsigned char PTR_FUN_00ab0908;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

unsigned long long  FUN_0068fd40();
double __fastcall FUN_0068fd50(int arg1, int _edx, int arg2);
void __fastcall SetTaxRate_0068FD70(int arg1, int _edx, int arg2, unsigned int arg3);
void __fastcall FUN_0068fe80(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0068fef0(int arg1);
void  FUN_00690090(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
int __fastcall FUN_006900c0(int *arg1);
void __fastcall FUN_006900f0(int arg1);
void __fastcall FUN_00690140(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_00690200(int *arg1, int _edx, uint arg2, int arg3);
void  FUN_006903a0(int arg1);
void  FUN_006903e0(int arg1, int arg2, unsigned int *arg3);
void  FUN_00690420(unsigned int *arg1, int arg2, unsigned int *arg3);
void __fastcall FUN_00690450(int arg1);
void __fastcall FUN_00690490(int arg1);
void __fastcall FUN_006904c0(int arg1);
void __fastcall FUN_00690500(int arg1);
bool __fastcall FUN_00690530(int arg1, int _edx, int *arg2);
longlong __fastcall GetTotalMonthlyExpense_00690990(int arg1);
longlong __fastcall FUN_00690a30(int *arg1);
void  FUN_00691030(int *arg1);
void  FUN_00691050(int *arg1, uint arg2, unsigned int arg3);
void  ChangeBudgetItemCost_00691100(int *arg1, uint arg2, unsigned int arg3, unsigned int arg4);
void  CopyBudgetItemProperties_006911D0(unsigned int arg1, int *arg2);
void __fastcall FUN_006915e0(int *arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int arg4, unsigned int *arg5, char arg6);
unsigned int  FUN_006937b0(uint arg1, int *arg2);
unsigned int *  FUN_00693df0(unsigned int *arg1, int arg2, unsigned int *arg3);
unsigned int  FUN_00695260(byte arg1);
unsigned int __fastcall FUN_00695290(int *arg1, int _edx, uint arg2, int *arg3);
uint  FUN_00695340(int arg1, int arg2);
bool  FUN_00695390(int arg1, int arg2);
void __fastcall FUN_00695570(int *arg1, int _edx, int arg2);
void __fastcall FUN_00695610(int arg1, int _edx, unsigned int arg2, int *arg3);
void __fastcall FUN_006956a0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall FUN_00695740(int arg1, int _edx, int *arg2);

class cSC4BudgetSimulator_0068FD10
{
public:
  long long GetTotalFunds();
  int GetLoanTimeInMonths();
  void SetTotalMonthlyExpense(long long value);
  void SetTotalYearlyExpense(long long value);
  void SetTotalMonthlyIncome(long long value);
  void SetTotalYearlyIncome(long long value);

  char unknown_0x000[0x28];
  long long totalFunds;
  char unknown_0x030[0x794];
  int loanTimeInMonths;
  char unknown_0x7c8[0x68];
  long long totalMonthlyIncome;
  long long totalYearlyIncome;
  long long totalMonthlyExpense;
  long long totalYearlyExpense;
};

#pragma code_seg(".text$0068FD10")
long long cSC4BudgetSimulator_0068FD10::GetTotalFunds()
{
  return totalFunds;
}

#pragma code_seg(".text$00694240")
unsigned int  FUN_00694240()
{
  return 0xe990be01;
}

#pragma code_seg(".text$00694250")
int cSC4BudgetSimulator_0068FD10::GetLoanTimeInMonths()
{
  return loanTimeInMonths;
}

#pragma code_seg(".text$00694280")
void cSC4BudgetSimulator_0068FD10::SetTotalMonthlyExpense(long long value)
{
  totalMonthlyExpense = value;
}

#pragma code_seg(".text$006942A0")
void cSC4BudgetSimulator_0068FD10::SetTotalYearlyExpense(long long value)
{
  totalYearlyExpense = value;
}

#pragma code_seg(".text$006942C0")
void cSC4BudgetSimulator_0068FD10::SetTotalMonthlyIncome(long long value)
{
  totalMonthlyIncome = value;
}

#pragma code_seg(".text$006942E0")
void cSC4BudgetSimulator_0068FD10::SetTotalYearlyIncome(long long value)
{
  totalYearlyIncome = value;
}

#pragma code_seg(".text$00695280")
unsigned int  FUN_00695280()
{
  return 0x8990be7a;
}
#pragma code_seg()
