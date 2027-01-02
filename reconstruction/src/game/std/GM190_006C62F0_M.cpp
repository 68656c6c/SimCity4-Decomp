#include <list>

struct G190_O_006C62F0;
struct G190_O_006C62F0 {
  virtual void vfn_0x0();
  virtual void vfn_0x4();
  virtual void Rel();
  virtual void vfn_0xc();
  virtual void Op();
  virtual void vfn_0x14();
  virtual void vfn_0x18();
  virtual void vfn_0x1c();
  virtual void vfn_0x20();
  virtual void vfn_0x24();
  virtual void vfn_0x28();
  virtual void vfn_0x2c();
  virtual void vfn_0x30();
  virtual void vfn_0x34();
  virtual void vfn_0x38();
  virtual void vfn_0x3c();
  virtual void vfn_0x40();
  virtual void vfn_0x44();
  virtual void vfn_0x48();
  virtual void vfn_0x4c();
  virtual void vfn_0x50();
  virtual void vfn_0x54();
  virtual void vfn_0x58();
  virtual void vfn_0x5c();
  virtual void vfn_0x60();
  virtual void vfn_0x64();
  virtual void vfn_0x68();
  virtual void vfn_0x6c();
  virtual void vfn_0x70();
  virtual void vfn_0x74();
  virtual void vfn_0x78();
  virtual void vfn_0x7c();
  virtual bool Chk(int);
};
struct G190_P_006C62F0 {
  virtual void vfn_0x0();
  virtual void vfn_0x4();
  virtual void vfn_0x8();
  virtual void vfn_0xc();
  virtual void vfn_0x10();
  virtual void vfn_0x14();
  virtual void vfn_0x18();
  virtual void vfn_0x1c();
  virtual void vfn_0x20();
  virtual void vfn_0x24();
  virtual void vfn_0x28();
  virtual void vfn_0x2c();
  virtual void vfn_0x30();
  virtual void vfn_0x34();
  virtual void vfn_0x38();
  virtual void vfn_0x3c();
  virtual void vfn_0x40();
  virtual void vfn_0x44();
  virtual void vfn_0x48();
  virtual void vfn_0x4c();
  virtual void vfn_0x50();
  virtual void Act(G190_O_006C62F0*,int,int);
};
struct G190_S_006C62F0 {
    char unknown_0x00[0x28];
    G190_P_006C62F0* p28;
    void F(std::list<G190_O_006C62F0*>& h);
};
#pragma code_seg(".text$006C62F0")
void G190_S_006C62F0::F(std::list<G190_O_006C62F0*>& h)
{
    std::list<G190_O_006C62F0*>::iterator end = h.end();
    for (std::list<G190_O_006C62F0*>::iterator n = h.begin(); n != end; ++n) {
        G190_O_006C62F0* o = *n;
        if (o->Chk(1)) p28->Act(o, 0, 0);
        o->Op();
        o->Rel();
    }
}
#pragma code_seg()
