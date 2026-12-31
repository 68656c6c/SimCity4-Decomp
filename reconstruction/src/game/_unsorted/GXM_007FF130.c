typedef unsigned int uint; typedef unsigned char byte;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_007ff130(unsigned int *self, int _edx, byte param_2);
unsigned int * __fastcall FUN_00800580(unsigned int *self, int _edx, byte param_2);
uint FUN_005e5620();
uint FUN_00975428();
extern unsigned char PTR_FUN_00abd2c4;
extern unsigned char PTR_FUN_00abd324;













/* mac: cS3DModelInstanceAnimatedSprite::LoadSpriteResource (mac 00139a34, fp) */



/* mac: cS3DModelInstanceAnimatedSprite::GetTextureResourceData (mac 00139294, fp) */



/* mac: cS3DModelInstanceAnimatedSprite::GetTextureData (mac 00138400, fp) */





















/* mac: __ZThn4_N31cS3DModelInstanceAnimatedSprite4PickEP15cSC4PickContext (mac 006784ce, fp) */









/* mac: cS3DModelInstanceAnimatedSprite::GetTextureData (mac 001393aa, fp) */



/* mac: cS3DModelInstanceAnimatedSprite::UpdateView (mac 00138d20, fp) */



/* mac: cS3DModelInstanceAnimatedSprite::Draw (mac 00139438, fp) */






/* mac: GetAnimatedModelFromResourceKey (mac 00139f80, fp) */



/* mac: __ZThn4_N31cS3DModelInstanceAnimatedSprite4DrawEP14SC4DrawContextb (mac 0067858c, fp) */















#pragma code_seg(".text$007FF130")
unsigned int * __fastcall FUN_007ff130(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00abd2c4;
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}



/* mac: cS3DCamera::cS3DCamera (mac 0010706e, fp) */






/* mac: cS3DCamera::ViewXform (mac 00106b6c, fp) */



/* mac: cS3DCamera::ProjectionMatrix (mac 00106ab6, fp) */









/* mac: cS3DCamera::GetEyeRay (mac 00106cd0, fp) */



#pragma code_seg(".text$00800580")
unsigned int * __fastcall FUN_00800580(unsigned int *self, int _edx, byte param_2)
{
  *self = &PTR_FUN_00abd324;
  FUN_00975428();
  if ((param_2 & 1) != 0) {
    FUN_005e5620(self);
  }
  return self;
}

















