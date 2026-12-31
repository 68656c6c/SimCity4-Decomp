bool __fastcall FUN_0079a480(int arg1, int _edx, int arg2, int *arg3, int *arg4);
































































#define P79_(a,b) a##b
#define P79(a,b) P79_(a,b)
#define W1 virtual void P79(w79slot,__COUNTER__)();
#define W4 W1 W1 W1 W1
#define W16 W4 W4 W4 W4
struct E79 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual int Get(); };
struct S79 { W16 W16 W16 W4 W4 W4 virtual void Show(int *, int *); };
struct O79 { int p0; S79 s; char pad_0x8[0xdc - 8]; E79 **b; E79 **e; char pad_0xe4[0xec - 0xe4]; int first; char pad_0xf0[0xf8 - 0xf0]; int base; int w; int gap; };
#pragma code_seg(".text$0079A480")
bool __fastcall FUN_0079a480(int arg1, int _edx, int arg2, int *arg3, int *arg4)
{
  O79 *o = (O79 *)arg1;
  E79 **it = o->b;
  E79 **end = o->e;
  int i = 0;
  for (; it != end; ++it, ++i) {
    if ((*it)->Get() == arg2) {
      *arg3 = o->base + 0x10;
      *arg4 = (i - o->first) * (o->gap + o->w) + o->w / 2;
      o->s.Show(arg3, arg4);
      return true;
    }
  }
  return false;
}








































































