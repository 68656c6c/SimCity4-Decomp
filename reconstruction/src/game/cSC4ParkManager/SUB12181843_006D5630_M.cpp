#include <list>
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t; typedef unsigned int size_t;


struct Occ65;
struct Ent65 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual __int64 Get(); virtual void Set(__int64);
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void SetPair(int, int);
    virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17(); virtual Ent65* Add(int, int); virtual void p19(); virtual Ent65* Find(int); };
struct QI65 { virtual void p0(); virtual void p1(); virtual void Release(); virtual void p3(); virtual int Count(); };
struct Occ65 { virtual bool QueryInterface(unsigned, void*); virtual void AddRef();
    virtual void p2(); virtual void p3(); virtual void p4(); virtual void p5();
    virtual int Prop(); virtual int GetType();
        virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
        virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21();
    virtual bool IsA(int); };
struct Mgr65 {
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9(); virtual void p10(); virtual void p11();
    virtual void p12(); virtual void p13(); virtual void p14(); virtual void p15();
    virtual void p16(); virtual void p17(); virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual Ent65* Lookup(int);
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90();
    virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c(); virtual void vfn_0xa0();
    virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac(); virtual void vfn_0xb0();
    virtual void vfn_0xb4();
    virtual void vfn_0xb8(); virtual void vfn_0xbc(); virtual void vfn_0xc0(); virtual void vfn_0xc4();
    virtual void vfn_0xc8();
    virtual bool Check(int, unsigned, void*); virtual void Note(int, int, int); };
struct Info65 { int id; int cnt; int c, d; int e, f; int g; int h; };
template <class T> struct AlC65 : std::allocator<T> {
    template <class U> struct rebind { typedef AlC65<U> other; };
    AlC65() {}
    template <class U> AlC65(const AlC65<U> &) {}
    T *allocate(size_t n, const void *hint = 0); // 0x00413DD0
};
typedef std::list<Occ65 *, AlC65<Occ65 *> > OccList65;
struct Sim65 {
    char p0[0x18];
    OccList65 l18;
    OccList65 l1c;
    char p20[4];
    Mgr65* m24;
    void F630(Occ65* occ);
};
#pragma code_seg(".text$006D5630")
void Sim65::F630(Occ65* occ)
{
    if (occ->GetType() == 0x278128a0 && occ->IsA(0x1006))
    {
        occ->AddRef();
        l18.push_back(occ);
        Info65 s;
        s.h = 0;
        if (m24->Check(occ->Prop(), 0xca639989, &s))
        {
            QI65* q;
            if (!occ->QueryInterface(0x87dda3a9, &q))
                return;
            Ent65* t = m24->Lookup(s.id);
            if (s.cnt == 0)
            {
                s.cnt = q->Count();
                m24->Note(occ->Prop(), s.g, s.cnt);
                if (s.cnt == 0)
                    goto rel;
            }
            {
                Ent65* e = t->Find(s.cnt);
                if (!e)
                {
                    e = t->Add(s.cnt, 0);
                    e->Add(2, 1);
                }
                e->SetPair(s.e, s.f);
                e->Set(e->Get() + 1);
            }
rel:
            q->Release();
        }
    }
    if (occ->GetType() == 0x278128a0 && occ->IsA(0x1702))
    {
        occ->AddRef();
        l1c.push_back(occ);
    }
}
#pragma code_seg()
