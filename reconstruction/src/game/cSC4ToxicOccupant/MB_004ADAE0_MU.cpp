typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned long long ulonglong_004ADAE0;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_004ADAE0;
extern unsigned char DAT_00b217e0_004ADAE0;
extern unsigned char DAT_00b43cd8_004ADAE0;
extern unsigned char DAT_00b43d1c_004ADAE0;
extern unsigned char PTR_DAT_00b09574_004ADAE0;
extern unsigned char PTR_FUN_00a80810_004ADAE0;
extern unsigned char PTR_FUN_00a8faf8_004ADAE0;
extern unsigned char PTR_FUN_00a8fb10_004ADAE0;
extern unsigned char PTR_FUN_00a8fb20_004ADAE0;
extern unsigned char PTR_FUN_00a8fc88_004ADAE0;
extern unsigned char PTR_FUN_00a8fca0_004ADAE0;
extern unsigned char PTR_FUN_00a8fd04_004ADAE0;
extern unsigned char PTR_FUN_00a8fd20_004ADAE0;
extern unsigned char PTR_FUN_00a8fda8_004ADAE0;
extern unsigned char PTR_PTR_00a80784_004ADAE0;
extern unsigned char PTR_PTR_00a81174_004ADAE0;
extern unsigned char PTR_PTR_00a8fc6c_004ADAE0;
extern unsigned char PTR_s_toxic_disaster_fx_00a8fc57_1_00b09580_004ADAE0;

















































// Offsets are counted from the interface part at +4 of the object, where "this" points.
class cSC4ToxicOccupant_004ADAE0
{
public:
  void GetBoundingBox(float *minCorner, float *maxCorner);

  char unknown_0x00[0x4c];
  float position[3];
};

#pragma code_seg(".text$004ADAE0")
void cSC4ToxicOccupant_004ADAE0::GetBoundingBox(float *minCorner, float *maxCorner)
{
  minCorner[0] = position[0] - 16.0f;
  minCorner[1] = position[1];
  minCorner[2] = position[2] - 16.0f;
  maxCorner[0] = position[0] + 16.0f;
  maxCorner[1] = position[1] + 8.0f;
  maxCorner[2] = position[2] + 16.0f;
}















































