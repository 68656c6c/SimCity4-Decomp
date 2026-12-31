#include "cS3DVector3.h"
struct Holder;
struct Inst {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void s8(void*); virtual void s9(void*); virtual void s10(void*);
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual unsigned s13(); virtual void s14(unsigned);
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual Holder* s19();
};
struct Holder {
    virtual void vfn_0x00(); virtual void s1(); virtual void s2(); virtual unsigned s3(); virtual void s4(Inst**, unsigned*);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void s9(bool);
};
struct Msg { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Inst* s3();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual float* s9(); };
struct Mgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual char s27(Inst*); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void s30(Inst*); virtual void s31(Inst*, int);
};
struct Alloc { int tag; void* p; char buf[0x28]; Inst** FUN_0048ee50(unsigned); };
struct Box { float a; float b; float c; float d; float e; float f; };
struct Xf { char ver; char flags; short pad; float m[9]; cS3DVector3 pos; float s; };
extern const float DAT_00a81228;
extern const float DAT_00a8eda0;
struct MM { char p[0x14]; Mgr* mgr; void Do(Msg*); };
#pragma code_seg(".text$0048FFF0")
void MM::Do(Msg* msg)
{
    Inst* m = msg->s3();
    Holder* h = m->s19();
    if (h != 0) {
        unsigned count;
        h->s1();
        count = h->s3();
        float f = *msg->s9();
        h->s9(f >= DAT_00a81228);
        if (count != 0) {
            Alloc al;
            cS3DVector3 cen; cS3DVector3 pos; Box box; Xf xf;
            al.tag = -1;
            al.p = 0;
            Inst** arr = al.FUN_0048ee50(count);
            h->s4(arr, &count);
            m->s8(&cen);
            for (unsigned i = 0; i < count; i++) {
                Inst* o = arr[i];
                box.a = 1.0f; box.b = 1.0f; box.c = 1.0f; box.d = 0.0f; box.e = 0.0f; box.f = 0.0f;
                o->s8(&box);
                pos.x = cen.x; pos.y = cen.y; pos.z = cen.z;
                if (f < DAT_00a81228) {
                    pos.y = cen.y - (box.e - box.b) * (DAT_00a81228 - f) * DAT_00a8eda0;
                }
                xf.m[0] = 1.0f; xf.m[3] = 0.0f; xf.m[6] = 0.0f;
                xf.m[1] = 0.0f; xf.m[4] = 1.0f; xf.m[7] = 0.0f;
                xf.m[2] = 0.0f; xf.m[5] = 0.0f; xf.m[8] = 1.0f;
                xf.s = 1.0f;
                xf.pos.x = 0.0f; xf.pos.y = 0.0f; xf.pos.z = 0.0f;
                xf.flags = 0;
                xf.ver = 0;
                o->s9(&xf);
                xf.pos.x = pos.x;
                xf.pos.y = pos.y;
                xf.pos.z = pos.z;
                xf.flags |= 1;
                xf.ver++;
                o->s10(&xf);
                unsigned fl = o->s13();
                if (f < DAT_00a81228) {
                    if (!(fl & 1)) {
                        o->s14(fl | 1);
                        if (mgr->s27(o)) mgr->s31(o, 5);
                    }
                } else {
                    if (fl & 1) {
                        o->s14(fl & ~1u);
                        if (mgr->s27(o)) mgr->s31(o, 5);
                    }
                }
                if (mgr->s27(o)) mgr->s30(o);
            }
            if (al.tag != -1 && al.p != 0) operator delete(al.p);
        }
        h->s2();
    }
}
#pragma code_seg()







