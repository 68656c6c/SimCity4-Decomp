struct cRZRect { int left, top, right, bottom; };
void *__cdecl G20NewArray_007E5BB0(unsigned size);   // 0x005E55E0
class cSC4ProgressScreen_007E5BB0
{
public:
    cSC4ProgressScreen_007E5BB0(const cRZRect &area, bool flag);   // 0x00776F90
    void *operator new(unsigned size) { return G20NewArray_007E5BB0(size); }
    virtual void vfn_0x00_007E5BB0();
    virtual unsigned AddRef();
    void Init();   // 0x007778D0
    char pad_0x4[0xc0 - 4];
};
#define V1(n) virtual void vfn_##n();
#define V8_007E5BB0(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7)
struct cGZWin {
    V8_007E5BB0(a) V8_007E5BB0(b) V8_007E5BB0(c) V8_007E5BB0(d) V8_007E5BB0(e) V8_007E5BB0(f)
    virtual const cRZRect &GetArea();   // 0xc0
};
struct cSC4View3DWinBase_007E5BB0 { virtual void vfn_0x00_007E5BB0(); char pad_0x4[0xc - 4]; };
struct cSC4View3DWin_007E5BB0 : cSC4View3DWinBase_007E5BB0, cGZWin {
    char pad_0x10[0x404 - 0x10];
    cSC4ProgressScreen_007E5BB0 *progressScreen;   // +0x404
    void CreateProgressScreen(bool flag);
};
#pragma code_seg(".text$007E5BB0")
void cSC4View3DWin_007E5BB0::CreateProgressScreen(bool flag)
{
    progressScreen = new cSC4ProgressScreen_007E5BB0(GetArea(), flag);
    progressScreen->AddRef();
    progressScreen->Init();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
