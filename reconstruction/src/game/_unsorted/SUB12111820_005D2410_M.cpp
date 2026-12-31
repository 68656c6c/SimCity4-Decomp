#include "gzcom.h"
template <class T> struct Ref_005D2410 {
    T *p;
    Ref_005D2410() : p(0) {}
    ~Ref_005D2410() { if (p) p->Release(); }
    T *operator->() const { return p; }
    operator T *() const { return p; }
    void **AsPPVoid() { if (p) { T *t = p; p = 0; t->Release(); } return (void **)&p; }
    Ref_005D2410 &operator=(T *o) { T *t = p; if (o != t) { if (o) o->AddRef(); p = o; if (t) t->Release(); } return *this; }
};
struct Obj_005D2410 : cIGZUnknown {};
struct DB_005D2410 : cIGZUnknown {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void e0(); virtual void e1();
    virtual bool Find(unsigned id, void **pp, int kind);      // 0x54
    virtual bool Create(unsigned id, void **pp);              // 0x58
    virtual void e2();
    virtual void Remove(Obj_005D2410 *o);                     // 0x60
};
struct Src_005D2410 : cIGZUnknown { virtual DB_005D2410 *GetDB(); };
struct Tgt_005D2410 : cIGZUnknown {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void f0(); virtual void f1(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
    virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98();
    virtual void vfn_0x9c(); virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8();
    virtual void vfn_0xac(); virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8();
    virtual void vfn_0xbc(); virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8();
    virtual void m0();
    virtual int Get();          // 0xd0
    virtual void m1(); virtual void m2();
    virtual void Set(int v);    // 0xdc
};
struct C_005D2410 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3();
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void f0(); virtual void f1();
    virtual bool IsReady();     // 0x58
    bool m04;
    Ref_005D2410<Tgt_005D2410> m08;
    Ref_005D2410<Src_005D2410> m0c;
    bool Init(Src_005D2410 *src, unsigned id, bool flag);
};
// @place 005D2410 ?Init@C_005D2410@@QAE_NPAUSrc_005D2410@@I_N@Z
bool C_005D2410::Init(Src_005D2410 *src, unsigned id, bool flag)
{
    if (!IsReady())
        return false;
    if (src) {
        m0c = src;
        DB_005D2410 *db = m0c->GetDB();
        Ref_005D2410<Obj_005D2410> o;
        if (!db->Find(id, (void **)&o.p, 2))
            db->Create(id, o.AsPPVoid());
        if (!o)
            return false;
        if (o->QueryInterface(0xc56b8f08, m08.AsPPVoid())) {
            m08->Set(flag ? 0 : m08->Get());
        } else {
            if (o)
                db->Remove(o);
            return false;
        }
    }
    m04 = m08 != 0;
    if (!m04)
        m0c = 0;
    return m04;
}
