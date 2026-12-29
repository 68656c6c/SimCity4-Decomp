#include <list>
//@@block 006AE830
struct St_006AE830{
virtual void d0_006AE830(){}
virtual void d1_006AE830(){}
virtual void d2_006AE830(){}
virtual void d3_006AE830(){}
virtual void d4_006AE830(){}
virtual void vfn_0x14(int*);
virtual void d6_006AE830(){}
virtual void vfn_0x1c(short *);
virtual void vfn_0x20(int*);
virtual void vfn_0x24(int*);
virtual void d10_006AE830(){}
virtual void d11_006AE830(){}
virtual void vfn_0x30(int*);
virtual void d13_006AE830(){}
virtual void d14_006AE830(){}
virtual void d15(){}
virtual void d16(){}
virtual void d17_006AE830(){}
virtual char vfn_0x48();
};
struct Tri_006AE830 { int a, b, c; };
struct Nd_006AE830 { Nd_006AE830 *next; Nd_006AE830 *prev; Tri_006AE830 v; };
struct L { Nd_006AE830 *head; };
void FUN_005d9730_006AE830(St_006AE830 *, unsigned, int *, int);
void *FUN_0090cf54_006AE830(int);
// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4FlammabilitySimulator_006AE830
{
public:
  bool Read(St_006AE830 *stream);

  char unknown_0x00[0x50];
  int unknown_0x50;
  int unknown_0x54;
  int unknown_0x58;
  int unknown_0x5c;
  char unknown_0x60[0x14];
  std::list<Tri_006AE830> list;
};

#pragma code_seg(".text$006AE830")
bool cSC4FlammabilitySimulator_006AE830::Read(St_006AE830 *stream)
{
  short ver;
  int n; Tri_006AE830 t;
  stream->vfn_0x1c(&ver);
  if (ver != 2) return false;
  FUN_005d9730_006AE830(stream, 0xc9bd939a, &unknown_0x50, 0);
  FUN_005d9730_006AE830(stream, 0xc9bd939a, &unknown_0x54, 0);
  stream->vfn_0x30(&unknown_0x5c);
  stream->vfn_0x14(&unknown_0x58);
  stream->vfn_0x24(&n);
  while (n--) {
    stream->vfn_0x20(&t.a);
    stream->vfn_0x20(&t.b);
    stream->vfn_0x20(&t.c);
    list.push_back(t);
  }
  return !stream->vfn_0x48();
}



