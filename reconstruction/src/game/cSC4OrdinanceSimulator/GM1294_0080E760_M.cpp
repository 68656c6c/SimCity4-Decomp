#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void RZSTLFree(void *block);
struct cRZString { int vt; char *p; int pad[3]; cRZString(const char *s); __forceinline ~cRZString() { vt = 0xa80810; if (p) RZSTLFree(p); } };
struct cFw { V64 V4 V1 virtual void AddHook(void (*fn)(), int n); };
struct cMsg {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void Register(void *p, int id, const cRZString &s, int n); };
extern cFw *DAT_00b43c94;
extern cMsg *DAT_00b43d5c;
extern char DAT_00b4e738;
void FUN_0080d3c0();
struct cSC4OrdinanceSimulator {
    int vt; int r4; int r8; char inited; char dirty; char pad[10]; int a[6];
    char Init();
    void LoadAllStandardOrdinances();
};
#pragma code_seg(".text$0080E760")
char cSC4OrdinanceSimulator::Init()
{
    if (!inited) {
        inited = 1;
        if (!DAT_00b4e738) {
            DAT_00b4e738 = 1;
            DAT_00b43c94->AddHook(FUN_0080d3c0, 0);
        }
        cMsg *m = DAT_00b43d5c;
        m->Register(&r4, 6, cRZString("cSC4OrdinanceSimulator"), 2);
        if (!dirty) {
            a[0] = 0; a[1] = 0; a[2] = 0; a[3] = 0; a[4] = 0; a[5] = 0;
            LoadAllStandardOrdinances();
        }
        dirty = 0;
    }
    return 1;
}
#pragma code_seg()


