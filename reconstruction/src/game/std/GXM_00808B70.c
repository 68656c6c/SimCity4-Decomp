typedef unsigned int uint; typedef unsigned char byte;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_00808b70(unsigned int *self, int _edx, byte param_2);
void __fastcall FUN_00809580(int *self, int _edx, int *param_2);
void __fastcall FUN_00809890(unsigned int *param_1);
unsigned int __fastcall FUN_00809ff0(unsigned int self, int _edx, byte param_2);
void __fastcall FUN_0080a0a0(int param_1);
void __fastcall SetFreePoolMax_0080A580(int self, int _edx, unsigned int param_2);
void __fastcall FlushFreePool_0080A590(int param_1);
void __fastcall FUN_0080ae70(unsigned int *param_1);
unsigned int * __fastcall FUN_0080b000(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_0090cf63();
uint FUN_00975428();
extern unsigned char PTR_FUN_00abd714;
extern unsigned char PTR_FUN_00abd92c;






















#pragma code_seg(".text$00808B70")
unsigned int * __fastcall FUN_00808b70(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00abd714;
  FUN_00975428();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}















/* mac: std::list<cPortLot*,std::allocator<cPortLot*>>::remove (mac 006267b6, calls) */
#pragma code_seg(".text$00809580")
void __fastcall FUN_00809580(int *self, int _edx, int *param_2)
{
  unsigned int *puVar1;
  unsigned int *puVar2;
  unsigned int *puVar3;
  unsigned int *puVar4;
  
  puVar1 = (unsigned int *)*self;
  puVar2 = (unsigned int *)*puVar1;
  while (puVar4 = puVar2, puVar4 != puVar1) {
    puVar2 = (unsigned int *)*puVar4;
    if (*param_2 == puVar4[2]) {
      puVar3 = (unsigned int *)puVar4[1];
      *puVar3 = puVar2;
      puVar2[1] = puVar3;
      FUN_0090cf63(puVar4);
    }
  }
  return;
}





















#pragma code_seg(".text$00809FF0")
unsigned int __fastcall FUN_00809ff0(unsigned int self, int _edx, byte param_2)
{
  ((uint (__fastcall*)())FUN_00809890)();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}





















#pragma code_seg(".text$0080A580")
void __fastcall SetFreePoolMax_0080A580(int self, int _edx, unsigned int param_2)
{
  *(unsigned int *)(self + 100) = param_2;
  ((uint (__fastcall*)())FUN_0080a0a0)();
  return;
}



#pragma code_seg(".text$0080A590")
void __fastcall FlushFreePool_0080A590(int param_1)
{
  unsigned int uVar1;
  
  uVar1 = *(unsigned int *)(param_1 + 100);
  *(unsigned int *)(param_1 + 100) = 0;
  ((uint (__fastcall*)())FUN_0080a0a0)();
  *(unsigned int *)(param_1 + 100) = uVar1;
  return;
}



/* mac: cS3DTextureBindingFactory::cS3DTextureBindingFactory (mac 0024152c, calls) */






/* mac: nS3D::CreateTextureFromBuffer (mac 0025ca98, fp) */



/* mac: nS3D::CreateCompressedTextureFromTextBuffer (mac 0025c7e2, fp) */



/* mac: nS3D::CreateTextureFromText (mac 0025cc28, fp) */






#pragma code_seg(".text$0080AE70")
void __fastcall FUN_0080ae70(unsigned int *param_1)
{
  *param_1 = &PTR_FUN_00abd92c;
  return;
}



#pragma code_seg(".text$0080B000")
unsigned int * __fastcall FUN_0080b000(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00abd92c;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}








