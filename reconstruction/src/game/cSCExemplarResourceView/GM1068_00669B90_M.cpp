#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G68a_Obj { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void F1c(int, int); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void F28(int, int); };
struct G68a_Res { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(void* key, unsigned iid, void** out, int, int); };
extern G68a_Res* DAT_00b43ca8;
struct G68a_View {
    V64 V64 V16 V4 V4 V1 V1 V1 virtual void Update(bool);
    char pad_0x4[0xe8 - 4]; int type; int pad; char key[0xc]; char pc; char fd;
    void assignCohort(int c);
};
#pragma code_seg(".text$00669B90")
void G68a_View::assignCohort(int c)
{
    G68a_Obj* o;
    bool ok = true;
    if (type == 0x5342861) {
        if (DAT_00b43ca8->Get(key, 0x452160fb, (void**)&o, 0, 0)) {
            o->F1c(c, 0);
            fd = 1;
            o->Release();
        }
    } else {
        if (DAT_00b43ca8->Get(key, 0xa52160f5, (void**)&o, 0, 0)) {
            o->F28(c, 0);
            fd = 1;
            ok = false;
            o->Release();
        }
    }
    Update(ok);
}
#pragma code_seg()


