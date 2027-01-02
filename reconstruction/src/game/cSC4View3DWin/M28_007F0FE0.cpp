#include "cSC4View3DWin.h"

#pragma code_seg(".text$007F0FE0")
cIGZUnknown *cSC4View3DWin::GetModelMaker()
{
  return modelMaker;
}

#pragma code_seg(".text$007F1010")
int32_t cSC4View3DWin::GetCoverageHelper()
{
  return reinterpret_cast<int32_t>(coverageHelper);
}

#pragma code_seg(".text$007F1020")
void cSC4View3DWin::SetLastSelectedBuilding(uint32_t building)
{
  lastSelectedBuilding = building;
  hasLastSelectedBuilding = true;
}

#pragma code_seg(".text$007F1040")
void cSC4View3DWin::SetLastSelectedLot(uint32_t lot)
{
  lastSelectedLot = lot;
  hasLastSelectedLot = true;
}

#pragma code_seg(".text$007F1060")
uint32_t cSC4View3DWin::GetLastSelectedBuilding()
{
  if (hasLastSelectedBuilding) {
    return lastSelectedBuilding;
  }
  return 0;
}

#pragma code_seg(".text$007F1080")
uint32_t cSC4View3DWin::GetLastSelectedLot()
{
  if (hasLastSelectedLot) {
    return lastSelectedLot;
  }
  return 0;
}

#pragma code_seg(".text$007F66A0")
void __fastcall GetZoomAndRotation(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 0xc);
  *arg3 = *(unsigned int *)(arg1 + 0x10);
  return;
}

#pragma code_seg(".text$007F66C0")
void __fastcall FUN_007f66c0(int arg1, int _edx, float *arg2)
{
  float f1;
  
  f1 = *arg2 - *(float *)(arg1 + 0x108);
  *arg2 = f1;
  *arg2 = f1 * *(float *)(arg1 + 0x458);
  f1 = *(float *)(arg1 + 0x114) - arg2[1];
  arg2[1] = f1;
  arg2[1] = f1 * *(float *)(arg1 + 0x45c);
  f1 = *(float *)(arg1 + 0x118) + arg2[2];
  arg2[2] = f1;
  arg2[2] = f1 * *(float *)(arg1 + 0x460);
  return;
}

#pragma code_seg(".text$007F6AB0")
void  FUN_007f6ab0(float *arg1, float *arg2, float *arg3)
{
  float f1;
  
  f1 = -(arg1[1] / arg2[1]);
  *arg3 = f1 * *arg2 + *arg1;
  arg3[1] = f1 * arg2[1] + arg1[1];
  arg3[2] = f1 * arg2[2] + arg1[2];
  return;
}

#pragma code_seg(".text$007F78A0")
double __fastcall FUN_007f78a0(int arg1, int _edx, float *arg2)
{
  return (((double)arg2[1] - (double)*(float *)(arg1 + 0x40)) *
          (double)*(float *)(arg1 + 0x450) +
          (((double)*arg2 - (double)*(float *)(arg1 + 0x3c)) *
           (double)*(float *)(arg1 + 0x448) +
          ((double)arg2[2] - (double)*(float *)(arg1 + 0x44)) *
          (double)*(float *)(arg1 + 0x44c)) * (double)*(float *)(arg1 + 0x454) +
         (double)*(float *)(arg1 + 0x118)) * (double)*(float *)(arg1 + 0x460);
}

#pragma code_seg(".text$007F7A00")
void __fastcall FUN_007f7a00(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 0x78);
  arg2[1] = *(unsigned int *)(arg1 + 0x7c);
  arg2[2] = *(unsigned int *)(arg1 + 0x80);
  *arg3 = *(unsigned int *)(arg1 + 0x84);
  arg3[1] = *(unsigned int *)(arg1 + 0x88);
  arg3[2] = *(unsigned int *)(arg1 + 0x8c);
  return;
}

#pragma code_seg(".text$007F8290")
void __fastcall FUN_007f8290(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4, unsigned int *arg5)
{
  *arg2 = *(unsigned int *)(arg1 + 0x2e4);
  arg2[1] = *(unsigned int *)(arg1 + 0x2ec);
  *arg3 = *(unsigned int *)(arg1 + 0x2f0);
  arg3[1] = *(unsigned int *)(arg1 + 0x2f8);
  *arg4 = *(unsigned int *)(arg1 + 0x2fc);
  arg4[1] = *(unsigned int *)(arg1 + 0x304);
  *arg5 = *(unsigned int *)(arg1 + 0x308);
  arg5[1] = *(unsigned int *)(arg1 + 0x310);
  return;
}
#pragma code_seg()
