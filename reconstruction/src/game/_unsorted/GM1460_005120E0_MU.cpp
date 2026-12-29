//@@block 005120E0
typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined4 * __fastcall FUN_005120e0_005120E0(undefined4 *arg1, int _edx, undefined4 *arg2);
struct SS_512_005120E0 { char* b; char* e; char* c; void FUN_00408a70_005120E0(const char*, const char*, char*);
    __forceinline void Asg(const SS_512_005120E0* o) { if (o != this) { char t; FUN_00408a70_005120E0(o->b, o->e, &t); } } };
struct XB_512_005120E0 { int x; };
struct RZS_512_005120E0 : XB_512_005120E0, SS_512_005120E0 {};

#pragma code_seg(".text$005120E0")
undefined4 * __fastcall FUN_005120e0_005120E0(undefined4 *arg1, int _edx, undefined4 *arg2)
{
    undefined4 *pu1;
    pu1 = arg2;
    *arg1 = *arg2;
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
    arg1[3] = arg2[3];
    arg1[4] = arg2[4];
    arg1[5] = arg2[5];
    arg1[6] = arg2[6];
    undefined4* r = arg2 + 7;
    SS_512_005120E0* ps = r ? (SS_512_005120E0*)(r + 1) : 0;
    ((RZS_512_005120E0*)(arg1 + 7))->Asg(ps);
    arg1[0xc] = pu1[0xc];
    *(undefined1 *)(arg1 + 0xd) = *(undefined1 *)(pu1 + 0xd);
    arg1[0xe] = pu1[0xe];
    arg1[0xf] = pu1[0xf];
    arg1[0x10] = pu1[0x10];
    arg1[0x11] = pu1[0x11];
    arg1[0x12] = pu1[0x12];
    arg1[0x13] = pu1[0x13];
    arg1[0x14] = pu1[0x14];
    arg1[0x15] = pu1[0x15];
    arg1[0x16] = pu1[0x16];
    arg1[0x17] = pu1[0x17];
    arg1[0x18] = pu1[0x18];
    *(undefined1 *)(arg1 + 0x19) = *(undefined1 *)(pu1 + 0x19);
    arg1[0x1a] = pu1[0x1a];
    return arg1;
}
#pragma code_seg()















