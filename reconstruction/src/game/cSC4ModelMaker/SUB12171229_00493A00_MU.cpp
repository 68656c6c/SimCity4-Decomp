#include <vector>
typedef unsigned char uchar; typedef unsigned int uint;
struct St_00493A00 { uchar f0; uchar f1; char p[0x12]; };
struct Inst_00493A00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void s15(St_00493A00*); virtual void s16(St_00493A00*); };
struct Mdl_00493A00 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual uint s3(); virtual void s4(Inst_00493A00**, uint*); };
struct Occ_00493A00 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual Mdl_00493A00* s19(); };
struct Cmd_00493A00 {
    Occ_00493A00* p; char a, b, c;
    Cmd_00493A00() : p(0) {}
    Cmd_00493A00(const Cmd_00493A00& o) : p(o.p) { if (p) p->AddRef(); a = o.a; b = o.b; c = o.c; }
    ~Cmd_00493A00() { if (p) p->Release(); }
    Cmd_00493A00& operator=(const Cmd_00493A00& o) { if (o.p) o.p->AddRef(); if (p) p->Release(); p = o.p; a = o.a; b = o.b; c = o.c; return *this; }
    void Set(Occ_00493A00* o) { if (p != o) { if (o) o->AddRef(); if (p) p->Release(); p = o; } }
};
struct Rend_00493A00 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual char s27(Inst_00493A00*);
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void s31(Inst_00493A00*, int); };
struct Alloc { int cap; void* heap; char buf[0x28]; Inst_00493A00** FUN_0048ee50(uint n); };
struct MM_00493A00 {
  char p0[0x14]; Rend_00493A00* f14; char p1[0xe4 - 0x18]; std::vector<Cmd_00493A00> defer; int ff0;
  void DoOccupantHilighted(Occ_00493A00* o, uint oldv, uint newv);
};
#pragma code_seg(".text$00493A00")
void MM_00493A00::DoOccupantHilighted(Occ_00493A00* o, uint oldv, uint newv)
{
  if (oldv != newv) {
    if (ff0) {
      {
        Cmd_00493A00 op;
        op.Set(o);
        op.a = 6;
        defer.push_back(op);
      }
      defer.back().b = (char)oldv;
      defer.back().c = (char)newv;
      return;
    }
    Mdl_00493A00* m = o->s19();
    if (m) {
      m->AddRef();
      St_00493A00 h;
      if (newv == 0) {
        h.f0 = 0;
        h.f1 = (uchar)newv;
      } else {
        h.f0 = 1;
        h.f1 = (uchar)newv;
      }
      uint cnt = m->s3();
      if (cnt) {
        Alloc al;
        al.cap = -1;
        al.heap = 0;
        Inst_00493A00** list = al.FUN_0048ee50(cnt);
        m->s4(list, &cnt);
        for (uint i = 0; i < cnt; i++) {
          Inst_00493A00* in = list[i];
          St_00493A00 st;
          in->s15(&st);
          st.f0 = (uchar)((st.f0 & 0xfe) + h.f0);
          st.f1 = h.f1;
          in->s16(&st);
          if (f14->s27(in))
            f14->s31(in, 1);
        }
        if (al.cap != -1 && al.heap)
          operator delete(al.heap);
      }
      m->Release();
    }
  }
}


#pragma code_seg()
