#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V2 V1 V1
#define V4 V1 V1 V1 V1
struct St6 {
  V4 V1
  virtual void B(void*);
  V1
  virtual void H(void*);
  V1
  virtual void U(void*);
  V2
  virtual void F(void*);
};
void __cdecl FUN_005da4f0(St6*, void*);
void __cdecl FUN_005da5b0(St6*, void*);
void __cdecl FUN_005da550(St6*, void*);
void __cdecl FUN_005db4b0(St6*, void*);
void __cdecl FUN_005a4ad0(St6*, void*);
void __cdecl FUN_005b0930(St6*, void*);
void __cdecl FUN_005811f0(St6*, void*);
void __cdecl FUN_005b09d0(St6*, void*);
void __cdecl FUN_005db350(St6*, void*);
struct D6 { unsigned f0; unsigned f4; unsigned f8; void Read(St6* s); };
#define P(o) ((char*)this + o)

#pragma code_seg(".text$005B0B50")
void D6::Read(St6* s)
{
    unsigned value;
    s->U(&value);
    f0 = value;
    s->U(&value);
    f8 = value & 0x7ff;
    FUN_005da4f0(s, P(0xc));
    s->F(P(0x14));
    s->U(P(0x18));
    s->F(P(0x1c));
    FUN_005da4f0(s, P(0x20));
    FUN_005da4f0(s, P(0x28));
    FUN_005da5b0(s, P(0x30));
    FUN_005da4f0(s, P(0x48));
    FUN_005da5b0(s, P(0x50));
    s->F(P(0x68));
    s->F(P(0x6c));
    s->F(P(0x70));
    s->F(P(0x74));
    s->F(P(0x78));
    FUN_005da550(s, P(0x7c));
    FUN_005db4b0(s, P(0x88));
    FUN_005a4ad0(s, P(0x94));
    FUN_005db4b0(s, P(0xa0));
    FUN_005db4b0(s, P(0xac));
    FUN_005db4b0(s, P(0xb8));
    FUN_005db4b0(s, P(0xc4));
    s->U(P(0xd0));
    s->B(P(0xd4));
    s->B(P(0xd5));
    s->F(P(0xd8));
    s->F(P(0xdc));
    FUN_005da550(s, P(0xe0));
    s->F(P(0xec));
    s->F(P(0xf0));
    FUN_005da550(s, P(0xf4));
    s->F(P(0x100));
    s->F(P(0x104));
    FUN_005b0930(s, P(0x108));
    s->F(P(0x114));
    FUN_005da4f0(s, P(0x118));
    FUN_005da550(s, P(0x120));
    FUN_005db4b0(s, P(0x12c));
    s->F(P(0x138));
    s->F(P(0x13c));
    s->F(P(0x140));
    s->F(P(0x144));
    s->F(P(0x148));
    s->F(P(0x14c));
    s->F(P(0x150));
    s->F(P(0x154));
    FUN_005da4f0(s, P(0x158));
    FUN_005811f0(s, P(0x160));
    s->H(P(0x16c));
    s->H(P(0x16e));
    s->F(P(0x170));
    FUN_005da4f0(s, P(0x174));
    FUN_005da4f0(s, P(0x17c));
    s->F(P(0x184));
    s->F(P(0x188));
    FUN_005da550(s, P(0x18c));
    s->F(P(0x198));
    s->F(P(0x19c));
    s->F(P(0x1a0));
    FUN_005db4b0(s, P(0x1a4));
    s->F(P(0x1b0));
    s->U(P(0x1b4));
    FUN_005b09d0(s, P(0x1b8));
    s->F(P(0x1c4));
    s->F(P(0x1d8));
    s->F(P(0x1dc));
    FUN_005db350(s, P(0x1e0));
    s->F(P(0x1ec));
    s->F(P(0x1f0));
    FUN_005db4b0(s, P(0x1f4));
    s->F(P(0x200));
}

#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_005B0B50_M.cpp
// replaces-volatile: separate local for the out parameter
