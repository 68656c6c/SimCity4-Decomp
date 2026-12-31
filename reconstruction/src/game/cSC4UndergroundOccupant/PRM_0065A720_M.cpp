typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
extern unsigned char DAT_00aaa588;
extern unsigned char DAT_00aaa8f4;
extern unsigned char DAT_00aaa8fc;
extern unsigned char DAT_00aaab9c;
extern unsigned char DAT_00aaaba0;
extern unsigned char DAT_00b0c960;
extern unsigned char DAT_00b0c968;
extern unsigned char DAT_00b0cb58;
extern unsigned char DAT_00b0cb80;
extern unsigned char DAT_00b0cdbc;
extern unsigned char DAT_00b0cfd4;
extern unsigned char DAT_00b23194;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d0c;
extern unsigned char DAT_00b43dd0;
extern unsigned char DAT_00b45250;
extern unsigned char DAT_00b46820;
extern unsigned char DAT_00b4682c;
extern unsigned char DAT_00b46830;
extern unsigned char DAT_00b46838;
extern unsigned char DAT_00b4683c;
extern unsigned char PTR_DAT_00b0cdc8;
extern unsigned char PTR_FUN_00aaa258;
extern unsigned char PTR_FUN_00aaa2a4;
extern unsigned char PTR_FUN_00aaa2a8;
extern unsigned char PTR_FUN_00aaa2c0;
extern unsigned char PTR_FUN_00aaa324;
extern unsigned char PTR_FUN_00aaa340;
extern unsigned char PTR_FUN_00aaa3c8;
extern unsigned char PTR_FUN_00aaa5ac;
extern unsigned char PTR_FUN_00aaa5c0;
extern unsigned char PTR_FUN_00aaa748;
extern unsigned char PTR_FUN_00aaa794;
extern unsigned char PTR_FUN_00aaa798;
extern unsigned char PTR_FUN_00aaa7a8;
extern unsigned char PTR_FUN_00aaa7c0;
extern unsigned char PTR_FUN_00aaa824;
extern unsigned char PTR_FUN_00aaa840;
extern unsigned char PTR_FUN_00aaa93c;
extern unsigned char PTR_FUN_00aaa950;
extern unsigned char PTR_FUN_00aaaa9c;
extern unsigned char PTR_FUN_00aaaaac;
extern unsigned char PTR_FUN_00aaaac4;
extern unsigned char PTR_FUN_00aaaad8;
extern unsigned char PTR_FUN_00aaaae8;
extern unsigned char PTR_FUN_00aaab00;
extern unsigned char PTR_FUN_00aaab14;
extern unsigned char PTR_FUN_00aaab24;
extern unsigned char PTR_FUN_00aaab3c;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00aa1f38;
extern unsigned char PTR_PTR_00aa75b0;

// Offsets are counted from the interface part at +4 of the object, where "this" points.
class cSC4UndergroundOccupant_0065A720
{
public:
  void GetPosition(float *position);

  char unknown_0x000[0x98];
  float unknown_0x098;
  char unknown_0x09c[0x4];
  float unknown_0x0a0;
  char unknown_0x0a4[0xc];
  float unknown_0x0b0;
  char unknown_0x0b4[0x4];
  float unknown_0x0b8;
  char unknown_0x0bc[0xc];
  float unknown_0x0c8;
  char unknown_0x0cc[0x4];
  float unknown_0x0d0;
  char unknown_0x0d4[0xc];
  float unknown_0x0e0;
  char unknown_0x0e4[0x4];
  float unknown_0x0e8;
  char unknown_0x0ec[0x15c];
  float unknown_0x248;
  float unknown_0x24c;
  float unknown_0x250;
  float unknown_0x254;
};

#pragma code_seg(".text$0065A720")
void cSC4UndergroundOccupant_0065A720::GetPosition(float *position)
{
    position[2] = 0.0f;
    *position = 0.0;
    position[1] = 3.4028235e+38;
    *position = unknown_0x098;
    position[2] = unknown_0x0a0;
    if (unknown_0x248 < 3.4028235e+38f)
    {
        position[1] = unknown_0x248;
    }
    *position = unknown_0x0b0 + *position;
    position[2] = unknown_0x0b8 + position[2];
    if (unknown_0x24c < position[1])
    {
        position[1] = unknown_0x24c;
    }
    *position = unknown_0x0c8 + *position;
    position[2] = unknown_0x0d0 + position[2];
    if (unknown_0x250 < position[1])
    {
        position[1] = unknown_0x250;
    }
    *position = unknown_0x0e0 + *position;
    position[2] = unknown_0x0e8 + position[2];
    if (unknown_0x254 < position[1])
    {
        position[1] = unknown_0x254;
    }
    *position = *position * 0.25f;
    position[2] = position[2] * 0.25f;
}
#pragma code_seg()
