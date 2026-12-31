typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned long long ulonglong_005D63A0_005D63A0;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_005D63A0_005D63A0;
extern unsigned char DAT_00b0a834_005D63A0_005D63A0;
extern unsigned char DAT_00b23034_005D63A0_005D63A0;
extern unsigned char DAT_00b2303c_005D63A0_005D63A0;
extern unsigned char DAT_00b43cd4_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00a80810_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2880_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2898_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa28fc_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2918_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa29a0_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2a3c_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2a60_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2a78_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2a88_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2aa0_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2ad4_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2af4_005D63A0_005D63A0;
extern unsigned char PTR_FUN_00aa2b00_005D63A0_005D63A0;
extern unsigned char PTR_PTR_00a81174_005D63A0_005D63A0;
extern unsigned char PTR_PTR_00aa29d4_005D63A0_005D63A0;
extern unsigned char PTR_PTR_00aa2a24_005D63A0_005D63A0;


































// Offsets are counted from the interface part at +4 of the object, where "this" points.
class cSC4FoundationOccupant_005D63A0
{
public:
  void GetBoundingBox(float *minCorner, float *maxCorner);

  char unknown_0x00[0x3c];
  float position[3];
  float size[3];
};

#pragma code_seg(".text$005D63A0")
void cSC4FoundationOccupant_005D63A0::GetBoundingBox(float *minCorner, float *maxCorner)
{
  minCorner[0] = position[0] - size[0] * 0.5f;
  maxCorner[0] = size[0] * 0.5f + position[0];
  minCorner[1] = position[1] - size[1];
  maxCorner[1] = position[1];
  minCorner[2] = position[2] - size[2] * 0.5f;
  maxCorner[2] = size[2] * 0.5f + position[2];
}





































































































