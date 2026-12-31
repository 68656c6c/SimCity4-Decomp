#include <vector>
struct Xf_004937D0 { char b0; char b1; char pad[2]; float m[9]; float t[3]; float s; };
struct IInst_004937D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void GetXf(Xf_004937D0* x); virtual void SetXf(const Xf_004937D0* x); };
struct IModel_004937D0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual unsigned Count(); virtual void GetInsts(IInst_004937D0** arr, unsigned* n); };
struct IOccM_004937D0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void GetPos(float* p);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual IModel_004937D0* GetModel(); };
struct IRend_004937D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual bool Has(IInst_004937D0* i); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void Update(IInst_004937D0* i); };
struct SAlloc_004937D0 { int state; IInst_004937D0** ptr; int buf[10]; IInst_004937D0** New(unsigned n); };
struct Cmd_004937D0 {
    IOccM_004937D0* p; char a, b, c;
    Cmd_004937D0() : p(0) {}
    Cmd_004937D0(const Cmd_004937D0& o) : p(o.p) { if (p) p->AddRef(); a = o.a; b = o.b; c = o.c; }
    ~Cmd_004937D0() { if (p) p->Release(); }
    Cmd_004937D0& operator=(const Cmd_004937D0& o) { if (o.p) o.p->AddRef(); if (p) p->Release(); p = o.p; a = o.a; b = o.b; c = o.c; return *this; }
    void Set(IOccM_004937D0* o) { if (p != o) { if (o) o->AddRef(); if (p) p->Release(); p = o; } }
};
struct ModelMaker_004937D0 { char pad_0x0[0x14]; IRend_004937D0* rend; char pad_0x18[0xcc]; std::vector<Cmd_004937D0> defer; int deferring;
  void DoOccupantMoved(IOccM_004937D0* occ, int unused, unsigned type); };
#pragma code_seg(".text$004937D0")
void ModelMaker_004937D0::DoOccupantMoved(IOccM_004937D0* occ, int unused, unsigned type)
{
    if (type == 0x74758926 || type == 0xa823821e || type == 0x278128a0)
    {
        if (deferring)
        {
            Cmd_004937D0 op;
            op.Set(occ);
            op.a = 5;
            defer.push_back(op);
            return;
        }
        float pos[3];
        occ->GetPos(pos);
        IModel_004937D0* m = occ->GetModel();
        if (m)
        {
            m->AddRef();
            unsigned n = m->Count();
            if (n)
            {
                SAlloc_004937D0 sa;
                sa.state = -1;
                sa.ptr = 0;
                IInst_004937D0** arr = sa.New(n);
                m->GetInsts(arr, &n);
                for (unsigned i = 0; i < n; ++i)
                {
                    IInst_004937D0* in = arr[i];
                    Xf_004937D0 x;
                    x.m[0] = 1.0f;
                    x.m[3] = 0;
                    x.m[6] = 0;
                    x.m[1] = 0;
                    x.m[4] = 1.0f;
                    x.m[7] = 0;
                    x.m[2] = 0;
                    x.m[5] = 0;
                    x.m[8] = 1.0f;
                    x.s = 1.0f;
                    x.t[0] = 0;
                    x.t[1] = 0;
                    x.t[2] = 0;
                    x.b1 = 0;
                    x.b0 = 0;
                    in->GetXf(&x);
                    x.t[0] = pos[0];
                    x.t[1] = pos[1];
                    x.t[2] = pos[2];
                    x.b1 |= 1;
                    x.b0++;
                    in->SetXf(&x);
                    if (rend->Has(in))
                    {
                        rend->Update(in);
                    }
                }
                if (sa.state != -1 && sa.ptr)
                {
                    operator delete(sa.ptr);
                }
            }
            m->Release();
        }
    }
}
#pragma code_seg()
