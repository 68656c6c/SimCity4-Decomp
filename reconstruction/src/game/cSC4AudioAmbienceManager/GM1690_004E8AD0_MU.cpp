#undef VP_
#undef VP
#undef V1
#undef V4
#undef V16
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Occ4E_004E8AD0 { virtual bool QI(unsigned, void **);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual void *AsPH(); virtual void vfn_0x1c(); virtual void GetPos(float *);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool F80(int); };
struct Q4E_004E8AD0 { V1 V1 virtual void Release(); V16 V16 V4 virtual void F9c(void *); };
struct Snd4E_004E8AD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void F2c(unsigned, int, int, int, int); };
struct Amb4E_004E8AD0 { int p0; int iface; char pad_u1[0x18]; Snd4E_004E8AD0 *snd; };
extern float DAT_00b21974_004E8AD0;
char __cdecl FUN_005fd390_004E8AD0(void *, unsigned, char *);
#pragma code_seg(".text$004E8AD0")
char __fastcall _AddOccupantSndInstance(Amb4E_004E8AD0 *s, int, Occ4E_004E8AD0 *occ, int a2, char a3)
{
    if (!occ)
    {
        return 0;
    }
    if (0 == occ->F80(5))
    {
        return 0;
    }
    char skip;
    skip = 0;
    FUN_005fd390_004E8AD0(occ->AsPH(), 0x29244db, &skip);
    char r_175;
    if (skip)
    {
        r_175 = 0;
    }
    else
    {
        Q4E_004E8AD0 *q = 0;
        if (occ->QI(0xa9b40f05, (void **)&q))
        {
            q->F9c(s ? &s->iface : 0);
        }
        if (s->snd)
        {
            float p[3];
            p[0] = DAT_00b21974_004E8AD0;
            p[1] = DAT_00b21974_004E8AD0;
            p[2] = DAT_00b21974_004E8AD0;
            occ->GetPos(p);
            int id = (int)occ + a2;
            s->snd->F2c(0xea451903, a2, id, a3 != 0, 0);
            s->snd->F2c(0xca45190f, id, (int)p[0], (int)p[1], (int)p[2]);
        }
        if (q != 0)
        {
            q->Release();
        }
        r_175 = 1;
    }
    return r_175;
}
#pragma code_seg()


