//@@block 005EE4B0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V8 V4 V4
struct cIGZUnknown_E4B0_005EE4B0 { virtual bool QueryInterface(unsigned, void **); virtual unsigned AddRef(); virtual unsigned Release(); };
struct I4_E4B0_005EE4B0 { virtual void d0_005EE4B0(); };
struct I8_E4B0_005EE4B0 { virtual void e0_005EE4B0(); };
struct IOcc_E4B0_005EE4B0
{
    V4 V1
    virtual bool IsInitialized();
    virtual bool Shutdown();
};
struct cIRes_E4B0_005EE4B0
{
    V1 V1
    virtual unsigned Release();
    V8 V4
    virtual void Remove(int id);
};
struct cGZDate_E4B0_005EE4B0 { int a[4]; ~cGZDate_E4B0_005EE4B0(); };
struct Blk_E4B0_005EE4B0 { int a, b; cGZDate_E4B0_005EE4B0 d8; cGZDate_E4B0_005EE4B0 d18; static void operator delete(void *p); };
template <class T> struct AutoPtr_E4B0_005EE4B0
{
    T *p;
    void Reset() { if (p) { delete p; p = 0; } }
};
struct cIATM_E4B0_005EE4B0
{
    V4 V1 V1
    virtual void Unregister(I8_E4B0_005EE4B0 *o, int flags);
};
cIATM_E4B0_005EE4B0 *SL_ATM_602600_005EE4B0();
class cSC4Occupant_E4B0_005EE4B0 : public cIGZUnknown_E4B0_005EE4B0, public I4_E4B0_005EE4B0, public I8_E4B0_005EE4B0, public IOcc_E4B0_005EE4B0
{
public:
    virtual bool Shutdown();
};
class cSC4PropOccupantTerrainDecal_E4B0_005EE4B0 : public cSC4Occupant_E4B0_005EE4B0
{
public:
    char pad_0x10[0x58 - 0x10];
    AutoPtr_E4B0_005EE4B0<Blk_E4B0_005EE4B0> m58;
    char pad_0x5c[0x6c - 0x5c];
    int m6c;
    char pad_0x70[0x78 - 0x70];
    int m78;
    char pad_0x7c[0x99 - 0x7c];
    bool m99;
    bool m9a;
    char p9b;
    cIRes_E4B0_005EE4B0 *m9c;
    virtual bool Shutdown();
};
inline void RelE4B0_005EE4B0(cIRes_E4B0_005EE4B0 *&p) { if (p) { cIRes_E4B0_005EE4B0 *r = p; p = 0; r->Release(); } }
#pragma code_seg(".text$005EE4B0")
bool cSC4PropOccupantTerrainDecal_E4B0_005EE4B0::Shutdown()
{
    if (IsInitialized())
    {
        if (m9c)
        {
            m9c->Remove(m6c);
            m6c = -1;
            RelE4B0_005EE4B0(m9c);
        }
        m78 = 0;
        m58.Reset();
        cSC4Occupant_E4B0_005EE4B0::Shutdown();
        if (m9a)
        {
            cIATM_E4B0_005EE4B0 *atm = SL_ATM_602600_005EE4B0();
            if (atm)
                atm->Unregister(this, 0xc0);
            m9a = false;
        }
        if (m99)
        {
            Release();
            m99 = false;
        }
    }
    return true;
}
#pragma code_seg()


