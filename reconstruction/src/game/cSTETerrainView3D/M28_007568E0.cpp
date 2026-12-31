typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int  FUN_00756690(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_00756750(int arg1, int _edx, unsigned int arg2);
void  FUN_007568f0();
void  FUN_00756910();
void  FUN_00756920();
void  FUN_00756930();
void  FUN_00756940();
void  FUN_00756950();
void  FUN_00756960();
void  FUN_00756970();
void __fastcall FUN_007569f0(int arg1, int _edx, int *arg2);
void  FUN_007571d0(int arg1);
void __fastcall FUN_007572a0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
int __fastcall FUN_007573f0(int arg1, int _edx, int arg2);
void __fastcall FUN_00757430(int arg1, int _edx, unsigned int *arg2);
void  FUN_00758700(int arg1, unsigned int *arg2, unsigned int *arg3);
void __fastcall LevelCell_00759750(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall FUN_007598a0(int *arg1);
void  FUN_007599b0(int arg1, int arg2);
extern unsigned char DAT_00ab4344;
extern unsigned char DAT_00ab4354;
extern unsigned char DAT_00b0d6fc;
extern unsigned char DAT_00b0d700;
extern unsigned char DAT_00b0d704;
extern unsigned char DAT_00b0d708;
extern unsigned char DAT_00b0d70c;
extern unsigned char DAT_00b0d710;
extern unsigned char DAT_00b0d714;
extern unsigned char DAT_00b0d718;
extern unsigned char DAT_00b0d719;
extern unsigned char DAT_00b0d71c;
extern unsigned char DAT_00b0d738;
extern unsigned char DAT_00b0d748;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b4bc5c;
extern unsigned char DAT_00b4bcd8;
extern unsigned char DAT_00b4be10;
extern unsigned char DAT_00b4c668;
extern unsigned char DAT_00b4c670;
extern unsigned char DAT_00b4c6ac;
extern unsigned char DAT_00b4c6b0;
extern unsigned char DAT_00b4c6b4;
extern unsigned char DAT_00b4c6b8;
extern unsigned char DAT_00b4c6bc;
extern unsigned char DAT_00b4c6c0;
extern unsigned char DAT_00b4c6c4;
extern unsigned char DAT_00b4c6c8;
extern unsigned char DAT_00b4c6cc;
extern unsigned char DAT_00b4c6d0;
extern unsigned char DAT_00b4c6d4;
extern unsigned char DAT_00b4c6d8;
extern unsigned char DAT_00b4c6f4;
extern unsigned char DAT_00b4c6f8;
extern unsigned char DAT_00b4c6fc;
extern unsigned char DAT_00b4c700;
extern unsigned char DAT_00b4c704;
extern unsigned char DAT_00b4c70c;
extern unsigned char DAT_00b4c710;
extern unsigned char DAT_00b4c720;
extern unsigned char DAT_00b4c730;
extern unsigned char DAT_00b4c734;
extern unsigned char DAT_00b4c738;
extern unsigned char DAT_00b4c744;
extern unsigned char DAT_00b4c748;
extern unsigned char DAT_00b4c74c;
extern unsigned char DAT_00b4c750;
extern unsigned char DAT_00b4c754;
extern unsigned char DAT_00b4c758;
extern unsigned char DAT_00b4c75c;
extern unsigned char DAT_00b4c760;
extern unsigned char DAT_00b4c764;
extern unsigned char DAT_00b4c768;
extern unsigned char DAT_00b4c790;
extern unsigned char DAT_00b4c7a0;
extern unsigned char DAT_00b4c7a4;
extern unsigned char DAT_00b4c7a8;
extern unsigned char DAT_00b4c7e0;
extern unsigned char DAT_00b4c7ec;
extern unsigned char DAT_00b4c7f0;
extern unsigned char DAT_00b4c808;
extern unsigned char PTR_FUN_00ab43e8;
extern unsigned char PTR_FUN_00ab4400;
extern unsigned char PTR_FUN_00ab4410;
extern unsigned char PTR_FUN_00ab4468;
extern unsigned char PTR_FUN_00ab4480;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a881c0;
extern unsigned char PTR_PTR_00ab4380;

int  FUN_00756690(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_00756750(int arg1, int _edx, unsigned int arg2);
void  FUN_007568f0();
void  FUN_00756910();
void  FUN_00756920();
void  FUN_00756930();
void  FUN_00756940();
void  FUN_00756950();
void  FUN_00756960();
void  FUN_00756970();
void __fastcall FUN_007569f0(int arg1, int _edx, int *arg2);
void  FUN_007571d0(int arg1);
void __fastcall FUN_007572a0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
int __fastcall FUN_007573f0(int arg1, int _edx, int arg2);
void __fastcall FUN_00757430(int arg1, int _edx, unsigned int *arg2);
void  FUN_00758700(int arg1, unsigned int *arg2, unsigned int *arg3);
void __fastcall LevelCell_00759750(int arg1, int _edx, uint arg2, uint arg3, unsigned int arg4);
void __fastcall FUN_007598a0(int *arg1);
void  FUN_007599b0(int arg1, int arg2);

// Offsets are counted from the interface part at +12 of the object, where "this" points.
class cSTETerrainView3D_007568E0
{
public:
  bool IsWaterGlareEnabled();

  char unknown_0x00[0x3d];
  bool waterGlareEnabled;
};

#pragma code_seg(".text$007568E0")
bool cSTETerrainView3D_007568E0::IsWaterGlareEnabled()
{
  return waterGlareEnabled;
}
#pragma code_seg()
