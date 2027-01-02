#include "SC4MessageIDs.h"
unsigned int  _HandleOccupantMessages(int *arg1);
int FUN_004e8d40(...);
int FUN_004e9da0(...);
int FUN_004ea270(...);
int HandleInsertOccupant_004EA7D0(...);
int FUN_004f20a0(...);


struct { virtual int s0(int); virtual int s1(int); virtual int s2(int); virtual int s3(int); virtual int s4(int); virtual int s5(int); virtual int s6(int); virtual int s7(int); virtual int s8(int); virtual int s9(int); virtual int s10(int); virtual int s11(int); virtual int s12(int); virtual int s13(int); virtual int s14(int); virtual int s15(int); virtual int s16(int); virtual int s17(int); virtual int s18(int); virtual int s19(int); virtual int s20(int); virtual int s21(int); virtual int s22(int); virtual int s23(int); virtual int s24(int); virtual int s25(int); virtual int s26(int); virtual int s27(int); virtual int s28(int); virtual int s29(int); virtual int s30(int); virtual int s31(int); virtual int s32(int); virtual int s33(int); virtual int s34(int); virtual int s35(int); virtual int s36(int); virtual int s37(int); virtual int s38(int); virtual int s39(int); virtual int s40(int); virtual int s41(int); virtual int s42(int); virtual int s43(int); virtual int s44(int); virtual int s45(int); virtual int s46(int); virtual int s47(int); virtual int s48(int); virtual int s49(int); virtual int s50(int); virtual int s51(int); virtual int s52(int); virtual int s53(int); virtual int s54(int); virtual int s55(int); virtual int s56(int); virtual int s57(int); virtual int s58(int); virtual int s59(int); virtual int s60(int); virtual int s61(int); virtual int s62(int); virtual int s63(int); virtual int s64(int); virtual int s65(int); virtual int s66(int); virtual int s67(int); virtual int s68(int); virtual int s69(int); virtual int s70(int); virtual int s71(int); virtual int s72(int); virtual int s73(int); virtual int s74(int); virtual int s75(int); virtual int s76(int); virtual int s77(int); virtual int s78(int); virtual int s79(int); virtual int s80(int); virtual int s81(int); virtual int s82(int); virtual int s83(int); virtual int s84(int); virtual int s85(int); virtual int s86(int); virtual int s87(int); virtual int s88(int); virtual int s89(int); virtual int s90(int); virtual int s91(int); virtual int s92(int); virtual int s93(int); virtual int s94(int); virtual int s95(int); virtual int s96(int); virtual int s97(int); virtual int s98(int); virtual int s99(int); virtual int s100(int); virtual int s101(int); virtual int s102(int); virtual int s103(int); virtual int s104(int); virtual int s105(int); virtual int s106(int); virtual int s107(int); virtual int s108(int); virtual int s109(int); virtual int s110(int); virtual int s111(int); virtual int s112(int); virtual int s113(int); virtual int s114(int); virtual int s115(int); virtual int s116(int); virtual int s117(int); virtual int s118(int); virtual int s119(int); virtual int s120(int); virtual int s121(int); virtual int s122(int); virtual int s123(int); virtual int s124(int); virtual int s125(int); virtual int s126(int); virtual int s127(int); };

struct IU972d { virtual bool QI(unsigned, void *); virtual int AddRef(); virtual int Release(); };
struct Pr972d { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Has(unsigned); };
struct Oc972d : IU972d { virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual Pr972d *Props(); };
struct Ms972d { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int S9();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int S14();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual IU972d *Data(); };
struct AR972d { Oc972d *p; void **FUN_004f20a0(); };
struct AM972d {
    void FUN_004ea270(Oc972d *);
    void HandleInsertOccupant_004EA7D0(Oc972d *);
    void FUN_004e8d40(Oc972d *);
    void FUN_004e9da0(IU972d *, int, int);
    char _HandleOccupantMessages(Ms972d *msg);
};
#pragma code_seg(".text$004EAD30")
char AM972d::_HandleOccupantMessages(Ms972d *msg)
{
    if (msg == 0)
    {
        return 0;
    }
    IU972d *data = msg->Data();
    if (data)
    {
        data->AddRef();
    }
    AR972d occ;
    occ.p = 0;
    {
        IU972d *lot = 0;
        switch (msg->Type())
        {
            case kSC4MessageRemoveOccupant:
            if (data && data->QI(0x26bb767e, occ.FUN_004f20a0()) && !occ.p->Props()->Has(0x29244db))
            {
                FUN_004ea270(occ.p);
            }
            break;
            case kSC4MessageInsertOccupant:
            if (data && data->QI(0x26bb767e, occ.FUN_004f20a0()))
            {
                if (!occ.p->Props()->Has(0x29244db))
                {
                    HandleInsertOccupant_004EA7D0(occ.p);
                }
            }
            break;
            case kSC4MessageMoveOccupant:
            if (data)
            {
                if (occ.p)
                {
                    Oc972d *o = occ.p;
                    occ.p = 0;
                    o->Release();
                }
                if (data->QI(0x26bb767e, &occ.p) && !occ.p->Props()->Has(0x29244db))
                {
                    FUN_004e8d40(occ.p);
                }
            }
            break;
            case 0xe99b3d4d:
            if (data)
            {
                if (lot != 0)
                {
                    IU972d *l = lot;
                    lot = 0;
                    l->Release();
                }
                if (data->QI(0xe818fced, &lot))
                {
                    IU972d * c_208 = lot;
                    FUN_004e9da0(c_208, (msg->S9()), (msg->S14()));
                }
            }
            break;
        }
        if (lot)
        {
            lot->Release();
        }
    }
    if (occ.p)
    {
        occ.p->Release();
    }
    if (data)
    {
        data->Release();
    }
    return 1;
}
#pragma code_seg()
