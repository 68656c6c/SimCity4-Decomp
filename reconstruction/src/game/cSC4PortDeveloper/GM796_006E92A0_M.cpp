#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct O {
    virtual void vfn_0x00(); virtual void add(); virtual void rel();
        virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
        virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
        virtual void set(int);
        virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
        virtual void rect(int *);
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual int type();
        virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
        virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
        virtual void last();
};
struct G {
    virtual void vfn_0x00(); virtual void lock(); virtual void unlock();
        virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
        virtual char put(O *, int, int, int);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void add(O *); virtual void rem(O *);
};
struct L { virtual void vfn_0x00(); virtual void lock(); virtual void unlock(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual O *get(int, int, int); };
struct K {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual int conv(int); };
struct W { V16 V16 V4 virtual G *group(); };
struct C {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual char make(int, int, int, int, int, O **); };
struct Rec { char pad_u1[0xc]; char dirty; char q; short x; short z; char r[6]; char busy; char s[7]; O *o; };
extern L *DAT_00b43d08;
extern K *DAT_00b43d18;
extern W *DAT_00b43d68;
struct S {
    char pad_u2[0x24]; C *m24;
    char F(Rec *rec, int key);
};
#pragma code_seg(".text$006E92A0")
char S::F(Rec *rec, int key) {
    if (rec->dirty) {
        L *l = DAT_00b43d08;
        l->lock();
        O *n = l->get(rec->x, rec->z, 1);
        rec->o = n;
        if (n)
            n->add();
        l->unlock();
        rec->dirty = 0;
    }
    O *o = rec->o;
    int k = DAT_00b43d18->conv(key);
    G *g = DAT_00b43d68->group();
    g->lock();
    rec->busy = 1;
    int t = o->type();
    int r[4];
    o->rect(r);
    int x0 = r[0];
    unsigned char w = (char)r[2] - (char)r[0];
    int y0 = r[1];
    unsigned char h = (char)r[3] - (char)r[1];
    w++;
    h++;
    g->add(o);
    g->rem(o);
    o->rel();
    rec->o = 0;
    o = 0;
    char ok = m24->make(x0, y0, w, h, t, &o);
    if (ok) {
        rec->o = o;
        o->set(k);
        o->last();
        ok = g->put(o, k, 0, 1);
    }
    g->unlock();
    return ok;
}
#pragma code_seg()


