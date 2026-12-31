#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Rel { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Tex { void Release(); };
struct Fw { V64 V4 V1 V1 virtual void RemoveHook(void*, int); };
extern Fw* DAT_00b43c94;
extern char DAT_00b4c740;
extern char DAT_00b4c7b0;
extern Rel* DAT_00b4c7a8;
extern Rel* DAT_00b4c7a0;
extern Rel* DAT_00b4c7b8;
extern Rel* DAT_00b4c704;
extern Rel* DAT_00b4c738;
extern Rel* DAT_00b4c73c;
extern Tex* DAT_00b4c698[5];
extern Tex* DAT_00b4c684[5];
extern void* DAT_00b4c670[5];
extern Tex* DAT_00b4c7b4;
extern Tex* DAT_00b4c628[16];
extern int DAT_00b4c744;
extern int DAT_00b4c748;
extern int DAT_00b4c74c;
extern int DAT_00b4c750;
extern int DAT_00b4c754;
extern float DAT_00b4c734;
extern float DAT_00b4c730;
void FUN_00758750();
void FUN_00756ca0();
struct TV { static char StaticShutdown(); };
#pragma code_seg(".text$00758BC0")
char TV::StaticShutdown()
{
    if (DAT_00b4c740) {
        DAT_00b4c740 = 0;
        DAT_00b43c94->RemoveHook((void*)StaticShutdown, 0);
        FUN_00758750();
        if (DAT_00b4c7a8) { DAT_00b4c7a8->Release(); DAT_00b4c7a8 = 0; }
        if (DAT_00b4c7a0) { DAT_00b4c7a0->Release(); DAT_00b4c7a0 = 0; }
        if (DAT_00b4c7b8) { DAT_00b4c7b8->Release(); DAT_00b4c7b8 = 0; }
        FUN_00756ca0();
        for (int i = 0; i < 5; i++) {
            if (DAT_00b4c698[i]) { DAT_00b4c698[i]->Release(); DAT_00b4c698[i] = 0; }
            if (DAT_00b4c684[i]) { DAT_00b4c684[i]->Release(); DAT_00b4c684[i] = 0; }
            if (DAT_00b4c670[i]) { operator delete(DAT_00b4c670[i]); DAT_00b4c670[i] = 0; }
        }
        if (DAT_00b4c7b4) { DAT_00b4c7b4->Release(); DAT_00b4c7b4 = 0; }
        for (Tex** p = DAT_00b4c628; (int)p < (int)(DAT_00b4c628 + 16); p++)
            if (*p) { (*p)->Release(); *p = 0; }
        DAT_00b4c7b0 = 0;
        if (DAT_00b4c704) { DAT_00b4c704->Release(); DAT_00b4c704 = 0; }
        if (DAT_00b4c738) { DAT_00b4c738->Release(); DAT_00b4c738 = 0; }
        if (DAT_00b4c73c) { DAT_00b4c73c->Release(); DAT_00b4c73c = 0; }
        DAT_00b4c744 = 0;
        DAT_00b4c748 = 0;
        DAT_00b4c74c = 0;
        DAT_00b4c750 = 0;
        DAT_00b4c754 = 0;
        DAT_00b4c734 = 0.0f;
        DAT_00b4c730 = 0.0f;
    }
    return 1;
}
#pragma code_seg()






