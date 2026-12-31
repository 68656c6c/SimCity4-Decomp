typedef unsigned int u32;
#define P(p,o) (*(u32*)((char*)(p)+(o)))
#define VT(o,off) ((*(void***)(o))[(off)/4])
#define V0(o,off) ((int(__fastcall*)(void*,int))VT(o,off))((void*)(o),0)
#define V1(o,off,a) ((int(__fastcall*)(void*,int,int))VT(o,off))((void*)(o),0,(int)(a))
#define V2(o,off,a,b) ((int(__fastcall*)(void*,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b))
#define V3(o,off,a,b,c) ((int(__fastcall*)(void*,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c))
#define V4(o,off,a,b,c,d) ((int(__fastcall*)(void*,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d))
#define V5(o,off,a,b,c,d,e) ((int(__fastcall*)(void*,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e))
#define V6(o,off,a,b,c,d,e,f) ((int(__fastcall*)(void*,int,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e),(int)(f))
extern "C" { }
extern int* DAT_00b43ccc;
void FUN_0058f940();
extern u32 PTR_FUN_00a9f264[], PTR_FUN_00a9f250[], PTR_FUN_00a9f240[], PTR_FUN_00a9f210[], PTR_FUN_00a9f1f8[], PTR_FUN_00a9f198[];

void __fastcall FUN_0058f940(int *p);

class cSC4EffectsManager_0058FD40
{
public:
  void *GetEffectMaps();
  float GetTallestBuildingAltitude();

  char unknown_0x000[0xd98];
  void *effectMaps;
  char unknown_0xd9c[0x4];
  float tallestBuildingAltitude;
};

#pragma code_seg(".text$0058FD40")
void *cSC4EffectsManager_0058FD40::GetEffectMaps()
{
    return effectMaps;
}


#pragma code_seg(".text$0058FD50")
float cSC4EffectsManager_0058FD40::GetTallestBuildingAltitude()
{
    return tallestBuildingAltitude;
}

#pragma code_seg()
