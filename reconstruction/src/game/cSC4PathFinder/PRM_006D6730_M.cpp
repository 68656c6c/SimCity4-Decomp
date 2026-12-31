typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int FUN_00910003(...);
extern unsigned char DAT_00ab20d8;
extern unsigned char DAT_00ab20e8;
extern unsigned char DAT_00b0d3d8;
extern unsigned char DAT_00b207e4;
extern unsigned char DAT_00b43d8c;
extern unsigned char PTR_FUN_00ab1fa0;
extern unsigned char PTR_FUN_00ab1fb8;
extern unsigned char PTR_FUN_00ab201c;
extern unsigned char PTR_FUN_00ab2034;
extern unsigned char PTR_FUN_00ab2084;
extern unsigned char PTR_FUN_00ab209c;
extern unsigned char PTR_FUN_00ab20ac;
extern unsigned char PTR_FUN_00ab2150;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00ab1800;
extern unsigned char PTR_PTR_00ab1e7c;

class cSC4PathFinder_006D6730
{
public:
  void ReleasePathNodes();

  char unknown_0x000[0x10];
  uint unknown_0x010;
  char unknown_0x014[0x10c];
  int unknown_0x120;
  char unknown_0x124[0x8];
  unsigned int unknown_0x12c[0xc07];
  int *unknown_0x3148;
  char unknown_0x314c[0x8];
  int unknown_0x3154;
  int unknown_0x3158;
  uint unknown_0x315c;
};

#pragma code_seg(".text$006D6730")
void cSC4PathFinder_006D6730::ReleasePathNodes()
{
    int i1;
    i1 = *unknown_0x3148;
    unknown_0x3154 = i1;
    unknown_0x3158 = i1 + 0x24000;
    unknown_0x315c = 0;
    FUN_00910003(unknown_0x12c,0,0xc07);
    if (unknown_0x120 != 0)
    {
        unknown_0x120 = 0;
    }
    unknown_0x010 = 0;
}
#pragma code_seg()
