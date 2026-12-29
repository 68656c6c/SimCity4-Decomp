// flags: eh
//@@block 006D5990
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct Unk_006D5990 { virtual char QI_006D5990(unsigned, void *); virtual int AddRef(); virtual int Release(); };
struct Props_006D5990 { V4 V4 V1 virtual void *GetData(unsigned id); };
struct Rec_006D5990 : Unk_006D5990 { V4 virtual Props_006D5990 *GetProps(); };
struct RKey_006D5990 { unsigned type, group, inst; };
struct RMgr_006D5990 { V1 V1 V1 virtual char Get(RKey_006D5990 *k, unsigned iid, Rec_006D5990 **out, int a, int b); };
extern RMgr_006D5990 *DAT_00b43ca8_006D5990;
void FUN_005fdac0_006D5990(Props_006D5990 *p, unsigned id, void *out);
void FUN_0090cf63_006D5990(void *);
inline void *operator new(unsigned, void *p) { return p; }
struct Pt_006D5990 { float x, y; Pt_006D5990(float a, float b) : x(a), y(b) {} Pt_006D5990(const Pt_006D5990 &o) { float a = o.x; float b = o.y; x = a; y = b; } };
struct TT_006D5990 { TT_006D5990() {} };
struct PV_006D5990 { Pt_006D5990 *b, *e, *c; void ins_006D5990(Pt_006D5990 *pos, const Pt_006D5990 &v, const TT_006D5990 &tag, unsigned a, bool b2);
  __forceinline void push_back(const Pt_006D5990 &x) { if (e != c) { new (e) Pt_006D5990(x); ++e; } else ins_006D5990(e, x, TT_006D5990(), 1, true); } };
struct Curve_006D5990 { char SetData(void *d); void SetPts(PV_006D5990 *v); };
struct PM_006D5990 { char pad_u1[0x34]; unsigned m34; Curve_006D5990 curve; bool ReadTuning(); };
#pragma code_seg(".text$006D5990")
bool PM_006D5990::ReadTuning()
{
    RKey_006D5990 key;
    key.type = 0x6534284a;
    key.group = 0x67cd5fa1;
    key.inst = 0x8a4805bc;
    Rec_006D5990 *rec;
    if (!DAT_00b43ca8_006D5990->Get(&key, 0xa52160f5, &rec, 0, 0))
    {
        return false;
    }
    Props_006D5990 *pr = rec->GetProps();
    FUN_005fdac0_006D5990(pr, 0xca480830, &m34);
    void *d = pr->GetData(0x4a6676ad);
    if (d)
        curve.SetData(d);
    else
    {
        PV_006D5990 v;
        v.b = 0;
        v.e = 0;
        v.c = 0;
        v.push_back(Pt_006D5990(0.0f, 50.0f));
        v.push_back(Pt_006D5990(100.0f, 1.0f));
        curve.SetPts(&v);
        if (v.b)
            FUN_0090cf63_006D5990(v.b);
    }
    rec->Release();
    return true;
}
#pragma code_seg()

