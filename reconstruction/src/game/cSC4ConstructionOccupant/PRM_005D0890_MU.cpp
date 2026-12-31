template <class T> struct W_prmw_005D0890 { T v; W_prmw_005D0890() {} W_prmw_005D0890(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005D0890 &operator=(T x) { v = x; return *this; } };
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V1 V1 V1 V4 V4 V4
struct Clock_005D0890 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual int Now(); };
extern "C" Clock_005D0890 *DAT_00b43d5c_005D0890;
extern "C" float DAT_00b0a7c8_005D0890;
extern "C" float DAT_00b0a7d8_005D0890;
extern "C" float DAT_00b0a7dc_005D0890;
extern "C" float DAT_00b22f94_005D0890;
struct TimerB_005D0890 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Start(); virtual void vfn_0x10(); virtual char IsRunning(); };
struct BldInfo_005D0890 { char pad_u1[0xa]; unsigned char stages; };
struct Bld_005D0890 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual BldInfo_005D0890 *Info(); };
struct Lot_005D0890 { V1 virtual void AddRef(); virtual void Release(); V16 V16 V4 V4 V4 V1 V1 V1 virtual Bld_005D0890 *Building(); };
struct Rect6_005D0890 { int a, b, c, d, e, f; };
struct Cell24_005D0890 { char pad_u2[0x18]; };
extern "C" void __stdcall FUN_0041d490_005D0890(void *a, int size, int n, void (*ctor)());
extern "C" void FUN_00466e10_005D0890();
__forceinline const int &MinI_005D0890(const int &a, const int &b) { return b < a ? b : a; }
struct ConstructionOccupant_005D0890 {
  char pad_u3[8]; TimerB_005D0890 m8; char pad_u4[0x5c]; Lot_005D0890 *lot; Bld_005D0890 *bld; char pad_0x70[0x3c];
  float baseH; char pad_0xb0[8]; float topH; char pad_0xbc[4]; Rect6_005D0890 rect; char pad_0xd8[0x2c];
  long hasCrane; char pad_0x108[0x38]; int m140; int startT; char pad_0x148[4]; int m14c; int stageLen; int m154;
  char pad_0x158[4]; float m15c; int s160; W_prmw_005D0890<int> s164; int s168; int s16c; int m170; int m174;
  float m178; int m17c; char pad_0x180[4]; int m184; int m188; float m18c; int m190;
  void SetLot(Lot_005D0890 *l);
  void FUN_005cad60_005D0890();
  void FUN_005cb9f0_005D0890(Cell24_005D0890 *c);
  void FUN_005ce360_005D0890(Cell24_005D0890 *c);
  void FUN_005cf790_005D0890(Cell24_005D0890 *c);
  void FUN_005cfa60_005D0890(Cell24_005D0890 *c, Rect6_005D0890 *r);
  unsigned char FUN_005cfc40_005D0890(Rect6_005D0890 *r);
  void FUN_005cbc10_005D0890();
  void FUN_005cec20_005D0890();
  void FUN_005cf380_005D0890();
  void FUN_005ca8d0_005D0890(const float *c);
  void FUN_005cc020_005D0890(float h);
  void FUN_005cbe10_005D0890(int yaw);
  void FUN_005cbd20_005D0890(unsigned id, bool v);
  void FUN_005ca960_005D0890();
};
#pragma code_seg(".text$005D0890")
void ConstructionOccupant_005D0890::SetLot(Lot_005D0890 *l)
{
    float t1;
    if (!m8.IsRunning())
    {
        m8.Start();
    }
    Lot_005D0890 *oldLot = lot;
    if (l != oldLot)
    {
        if (l)
        {
            l->AddRef();
        }
        lot = l;
        if (!(!oldLot))
        {
            oldLot->Release();
        }
    }
    Bld_005D0890 *t = bld;
    if (t)
    {
        bld = 0;
        t->Release();
    }
    if (lot)
    {
        Bld_005D0890 *nb = lot->Building();
        if (!nb)
        {
            Lot_005D0890 *q = lot;
            if (q)
            {
                lot = 0;
                q->Release();
            }
            return;
        }
        Bld_005D0890 *ob = bld;
        if (nb != ob)
        {
            nb->AddRef();
            bld = nb;
            if (ob)
            {
                ob->Release();
            }
        }
        FUN_005cad60_005D0890();
        Cell24_005D0890 cells[8];
        FUN_0041d490_005D0890(cells, 0x18, 8, FUN_00466e10_005D0890);
        FUN_005cb9f0_005D0890(cells);
        FUN_005ce360_005D0890(cells);
        FUN_005cf790_005D0890(cells);
        Rect6_005D0890 r;
        r.a = rect.a;
        r.b = rect.b;
        r.c = rect.c;
        r.d = rect.d;
        r.e = rect.e;
        r.f = rect.f;
        FUN_005cfa60_005D0890(cells, &r);
        FUN_005cfc40_005D0890(&r);
        FUN_005cbc10_005D0890();
        FUN_005cec20_005D0890();
        FUN_005cf380_005D0890();
        startT = DAT_00b43d5c_005D0890->Now();
        int n = bld->Info()->stages;
        if (n == 0)
        {
            n = 10;
        }
        unsigned one;
        one = 1;
        t1 = (m15c - baseH) * DAT_00b0a7d8_005D0890 + 12582912.0f;
        int x = *(int *)&t1 + 0xb4c00000;
        s160 = MinI_005D0890(x, one);
        {
            float t2 = DAT_00b0a7c8_005D0890 * DAT_00b0a7d8_005D0890 + 12582912.0f;
            x = *(int *)&t2 + 0xb4c00000;
        }
        s164 = MinI_005D0890(x, one);
        float t3 = (topH - baseH) * DAT_00b0a7dc_005D0890 + 12582912.0f;
        x = *(int *)&t3 + 0xb4c00000;
        int r3 = MinI_005D0890(x, one);
        int len = stageLen;
        int s4 = s164;
        int s0 = s160;
        int rem = n - s4 * len - s0 - r3;
        s168 = r3;
        if (rem < len)
        {
            rem = len;
        }
        m140 = 0;
        m154 = 0;
        m170 = 0;
        s16c = (unsigned)rem / (unsigned)len;
        m14c = startT + s0;
        FUN_005ca8d0_005D0890(&DAT_00b22f94_005D0890);
        FUN_005cc020_005D0890((float)(baseH + 0.001));
        if (hasCrane)
        {
            float y = m178;
            m190 = m17c;
            m18c = y;
            m184 = 1;
            m188 = 0;
            m174 = 2;
            FUN_005cbe10_005D0890(*(int *)&y);
        }
        FUN_005cbd20_005D0890(0x49e7b1e2, 1);
        FUN_005cbd20_005D0890(0xc9e7b1e8, 1);
    }
    FUN_005ca960_005D0890();
}
#pragma code_seg()
