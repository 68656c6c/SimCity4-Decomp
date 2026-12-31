#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct GZU { virtual bool QI(unsigned int id, void** out); virtual int AddRef(); virtual int Release(); };
struct NetOcc : GZU { V4 V4 V1 virtual unsigned int Flags(); V16 V16 V4 V4 V4 V1 V1 virtual void GetCell(int* x, int* z); };
struct Occ : GZU {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual int Type(); };
struct OccMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual bool Remove(Occ* o, int a, int b); };
extern OccMgr* DAT_00b43d0c;
struct Info6 { int a; char b; int c; };
struct Tool6 { V64 V4 V4 virtual void Apply(int cell, Info6* inf, int z); int GetCellInfo(int key); char unknown_0x04[0x4c]; char m50; };
struct Mgr6 { char RemoveOrReplaceOccupant(Tool6* tool, Occ* occ, bool* out); };
#pragma code_seg(".text$006110B0")
char Mgr6::RemoveOrReplaceOccupant(Tool6* tool, Occ* occ, bool* out)
{
    if (occ && (occ->Type() & 1)) {
        NetOcc* no = 0;
        if (occ->QI(0xa821ef94, (void**)&no)) {
            if (no->Flags() & 0x100000) {
                int x, z;
                no->GetCell(&x, &z);
                int cell = tool->GetCellInfo((z << 16) + x);
                if (DAT_00b43d0c->Remove(occ, 0, 0)) {
                    Info6 inf;
                    inf.a = 0;
                    inf.b = 0;
                    inf.c = 0;
                    tool->m50 = 1;
                    tool->Apply(cell, &inf, 0);
                    *out = 1;
                    if (no) no->Release();
                    return 1;
                }
            } else {
                char r = DAT_00b43d0c->Remove(occ, 0, 0);
                if (no) no->Release();
                return r;
            }
        }
        if (no) no->Release();
    }
    return 0;
}
#pragma code_seg()






