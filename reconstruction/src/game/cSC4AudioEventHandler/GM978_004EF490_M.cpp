#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int u32;
struct IUnk490 { virtual int QI(u32, void**); virtual int AddRef(); virtual int Release(); };
struct IFw490 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual bool GetSystemService(u32, u32, void**); };
IFw490* RZGetFrameWork_490();
struct SndPtr490 { IUnk490* p; __forceinline SndPtr490() { p = 0; IFw490* fw = RZGetFrameWork_490(); if (fw) fw->GetSystemService(0x1af85bfb, 0x3af85bb7, (void**)&p); } ~SndPtr490(); };
struct IObj490 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual u32 GetVal(); };
struct IMsg490 { virtual int QI(u32, void**); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual u32 GetType(); virtual void vfn_0x14(); virtual IObj490* GetData(); };
struct IWinX490 { virtual int QI(u32, void**); virtual int AddRef(); virtual int Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Set(int, u32); };
struct AutoRef490 { IWinX490* p; __forceinline AutoRef490() { p = 0; } __forceinline ~AutoRef490() { if (p) p->Release(); } void** AsPP(); };
struct ISS490 { V16 V16 V4 V4 V1 V1 V1 virtual void Get(void**); };
ISS490* SS_490();
struct IM14_490 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void Post(void (*)(), int, int); };
void Cb4EF120();
struct H490 { char unknown_0x00[0x14]; IM14_490* m14; bool HandleTorch(IMsg490*); bool DoMessage(IMsg490* msg); };
#pragma code_seg(".text$004EF490")
bool H490::DoMessage(IMsg490* msg)
{
    if (!m14) return true;
    SndPtr490 snd;
    IUnk490* q = 0;
    msg->QI(0x65297976, (void**)&q);
    switch (msg->GetType()) {
    case 0xbaab7a4: {
        u32 v = msg->GetData()->GetVal();
        AutoRef490 w;
        SS_490()->Get(w.AsPP());
        w.p->Set(0x7f, v);
        break; }
    case 0xa106122: case 0x2a106113: case 0x4a106126: case 0x8a10611a: case 0x8a10611d: case 0xaa96fe8f:
        HandleTorch(msg);
        break;
    case 0xaa36d9b6:
        m14->Post(Cb4EF120, 0, 0);
        break;
    }
    if (q) q->Release();
    return false;
}
#pragma code_seg()



