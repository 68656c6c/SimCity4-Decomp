typedef unsigned int uint;
typedef unsigned long long ulonglong_004DC340;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_004DC340;
extern unsigned char DAT_00000008_004DC340;
extern unsigned char DAT_00a92b40_004DC340;
extern unsigned char DAT_00a92c40_004DC340;
extern unsigned char DAT_00b097a8_004DC340;
extern unsigned char DAT_00b097ac_004DC340;
extern unsigned char DAT_00b097b0_004DC340;
extern unsigned char DAT_00b097b4_004DC340;
extern unsigned char DAT_00b097b8_004DC340;
extern unsigned char DAT_00b21924_004DC340;
extern unsigned char DAT_00b21928_004DC340;
extern unsigned char DAT_00b21930_004DC340;
extern unsigned char DAT_00b43ca8_004DC340;
extern unsigned char DAT_00b43cb8_004DC340;
extern unsigned char DAT_00b43ccc_004DC340;
extern unsigned char DAT_00b43cec_004DC340;
extern unsigned char DAT_00b43cf4_004DC340;
extern unsigned char DAT_00b43d08_004DC340;
extern unsigned char DAT_00b43d10_004DC340;
extern unsigned char DAT_00b43d14_004DC340;
extern unsigned char DAT_00b43d1c_004DC340;
extern unsigned char DAT_00b43d38_004DC340;
extern unsigned char DAT_00b43db0_004DC340;
extern unsigned char PTR_FUN_00a80810_004DC340;
extern unsigned char PTR_FUN_00a86364_004DC340;
extern unsigned char PTR_FUN_00a92958_004DC340;
extern unsigned char PTR_FUN_00a92968_004DC340;
extern unsigned char PTR_FUN_00a92a00_004DC340;
extern unsigned char PTR_FUN_00a92a10_004DC340;
extern unsigned char PTR_FUN_00a92ac0_004DC340;
extern unsigned char PTR_FUN_00a92c94_004DC340;
extern unsigned char PTR_FUN_00a92ca8_004DC340;
extern unsigned char PTR_PTR_00a81174_004DC340;
extern unsigned char PTR_PTR_00a8298c_004DC340;




















































class cSC4ZoneManager_004DC340
{
public:
  bool GetTextureForZone(uint arg2, unsigned int *arg3);

  char unknown_0x000[0x2e0];
  unsigned int zoneTextures[16];
};

#pragma code_seg(".text$004DC340")
bool cSC4ZoneManager_004DC340::GetTextureForZone(uint arg2, unsigned int *arg3)
{
  if (arg2 < 0x10) {
    *arg3 = 0x7ab50e44;
    arg3[1] = 0x1abe787d;
    arg3[2] = zoneTextures[arg2];
    return 1;
  }
  return 0;
}





