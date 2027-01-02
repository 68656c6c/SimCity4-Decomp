struct LuaS {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void pop(int); };
struct LuaRef {
  LuaS* L; void* vt; void* p; void* e; void* c; int x; int idx; char bad; char pad_u1[3];
  LuaRef* ctor(LuaS* l, void* a);
};
struct IVec { int* b; int* e; int* c; };
char __cdecl FUN_005fb5c0(LuaS*, const char*, void*, int);
char __cdecl FUN_005fb4e0(LuaS*, const char*, void*, int);
char __cdecl FUN_005fb6a0(LuaS*, const char*, int);
char __cdecl FUN_005fc100(LuaS*, IVec*, int);
void RZSTLFree(void *block);
struct ScriptSys650 { char pad_u2[0x18]; LuaS* L; char ImportPlayerDriveParams(void* a, char* p); };
#define RF(fn,name,off) fn(t.L, name, p + off, t.idx); if (t.idx == -1) goto done;
#pragma code_seg(".text$0051DC20")
char ScriptSys650::ImportPlayerDriveParams(void* a, char* p)
{
    LuaRef t;
    t.ctor(L, a);
    if (!t.bad)
    {
        if (t.idx != -1)
        {
            RF(FUN_005fb5c0, "MinZoom", 0)
      RF(FUN_005fb5c0, "StartingZoom", 4)
      RF(FUN_005fb4e0, "MaxSpeed", 8)
      RF(FUN_005fb4e0, "MinSpeed", 0xc)
      RF(FUN_005fb4e0, "AccelPerSecond", 0x10)
      RF(FUN_005fb4e0, "DecelPerSecond", 0x14)
      RF(FUN_005fb4e0, "DecaySpeedPerSec", 0x1c)
      RF(FUN_005fb4e0, "MaxTurnAngle", 0x20)
      RF(FUN_005fb4e0, "TurnPerSec", 0x2c)
      RF(FUN_005fb4e0, "RestoreTurnPerSec", 0x30)
      RF(FUN_005fb4e0, "TurnAngleThreshhold", 0x34)
      RF(FUN_005fb4e0, "GripPercentage", 0x38)
      RF(FUN_005fb4e0, "GuardrailDotTolerance", 0x3c)
      RF(FUN_005fb4e0, "GuardrailDistance", 0x40)
      RF(FUN_005fb4e0, "GuardrailPercentage", 0x44)
      RF(FUN_005fb4e0, "OffRoadSpeedModifier", 0x18)
      RF(FUN_005fb4e0, "RelativeDensity", 0x48)
      RF(FUN_005fb4e0, "TrainDerailmentThrottleDuration", 0x4c)
      RF(FUN_005fb4e0, "TrainFullThrottlePitchMax", 0x50)
      RF(FUN_005fb4e0, "MaxTapDuration", 0x54)
      RF(FUN_005fb4e0, "TankTurnInPlace", 0x58)
      RF(FUN_005fb4e0, "HitPoints", 0x5c)
      RF(FUN_005fb4e0, "AccelRate", 0x60)
      RF(FUN_005fb4e0, "BankRate", 0x64)
      RF(FUN_005fb4e0, "ClimbRate", 0x68)
      RF(FUN_005fb4e0, "DiveRate", 0x6c)
      RF(FUN_005fb4e0, "RudderRate", 0x70)
      RF(FUN_005fb4e0, "ReturnToCenterFactor", 0x74)
      RF(FUN_005fb4e0, "MinThrottle", 0x78)
      RF(FUN_005fb4e0, "FlapRateClimb", 0x7c)
      RF(FUN_005fb4e0, "FlapRateDive", 0x80)
      RF(FUN_005fb4e0, "LandingThrottle", 0x84)
      RF(FUN_005fb4e0, "LandingElevator", 0x88)
      RF(FUN_005fb4e0, "TrimRate", 0x8c)
      FUN_005fb4e0(t.L, "MaxTrim", p + 0x90, t.idx);
        }
        done:
        LuaS* c_44 = *(LuaS* volatile*)&L;
        if (FUN_005fb6a0(c_44, "OffRoadTurnAngleRange", t.idx))
        {
            IVec v;
            v.b = 0;
            v.e = 0;
            v.c = 0;
            FUN_005fc100(L, &v, -1);
            if (v.b != v.e)
            {
                *(int*)(p + 0x24) = v.b[0];
            }
            if ((unsigned)(v.e - v.b) > 1)
            {
                *(int*)(p + 0x28) = v.b[1];
            }
            L->pop(1);
            if (v.b)
            {
                RZSTLFree(v.b);
            }
        }
    }
    t.vt = (void*)0xa80810;
    if (t.p)
    {
        RZSTLFree(t.p);
    }
    return 1;
}
#pragma code_seg()
