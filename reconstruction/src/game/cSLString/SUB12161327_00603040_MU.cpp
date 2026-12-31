typedef unsigned int uint;
struct Str2_00603040 { int x[5]; Str2_00603040(char*); ~Str2_00603040(); };
struct Key { uint type; uint group; uint inst; };
struct Res_00603040 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f2(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual int f6(); virtual int f7(); };
struct Db_00603040 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual char f4(Key*,uint,Res_00603040**,int,int); };
struct Lm_00603040 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int f7(); };
struct Out_00603040 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void f3(int,int);
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
  virtual void f15(int);
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void f20(int,Str2_00603040*);
  virtual void vfn_0x54(); virtual void vfn_0x58(); virtual int f23(Str2_00603040*,int,int);
};
struct Flt_00603040 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual char f9(Out_00603040*,Out_00603040*); };
extern Db_00603040* DAT_00b43ca8_00603040;
extern Flt_00603040* DAT_00b43cdc_00603040;
extern char DAT_00aa6e70_00603040[];
extern char DAT_00aa6e6c_00603040[];
Lm_00603040* FUN_00913d7a_00603040();
inline void *operator new(unsigned, void *p) { return p; }
// a and b are function-local statics in the original; their atexit destructors
// (0x00A7BFC0, 0x00A7BFA0) are separate functions, so guard, objects and destructors are named here.
extern Str2_00603040 DAT_00b43e14_00603040_00603040;
extern Str2_00603040 DAT_00b43e00_00603040_00603040;
extern unsigned DAT_00b43e28_00603040_00603040;
void __cdecl Dtor_00A7BFC0_00603040_00603040();
void __cdecl Dtor_00A7BFA0_00603040_00603040();
extern "C" int __cdecl atexit(void (__cdecl *)());
#pragma code_seg(".text$00603040")
char FUN_00603040_00603040(Out_00603040* out, int group, uint inst, Flt_00603040* flt)
{
  Db_00603040* db = DAT_00b43ca8_00603040;
  char ok = 0;
  if (!db) goto fail;
  {
    Res_00603040* res = 0;
    Key k;
    int lang = FUN_00913d7a_00603040()->f7();
    k.group = group + lang;
    k.type = 0x2026960b;
    k.inst = inst;
    if (res) { Res_00603040* t = res; res = 0; t->f2(); }
    ok = db->f4(&k,0x89b7dc8,&res,0,0);
    if (!ok) {
      if (lang) {
        k.group = group;
        if (res) { Res_00603040* t = res; res = 0; t->f2(); }
        ok = db->f4(&k,0x89b7dc8,&res,0,0);
      }
    }
    if (ok) {
      Res_00603040* r = res;
      out->f3(r->f6(),r->f7());
      if (!flt) flt = DAT_00b43cdc_00603040;
      if (flt) ok = flt->f9(out,out);
      else ok = 1;
    }
    if (res) res->f2();
  }
  if (ok) {
    if (!(DAT_00b43e28_00603040_00603040 & 1)) {
      DAT_00b43e28_00603040_00603040 |= 1;
      new (&DAT_00b43e14_00603040_00603040) Str2_00603040(DAT_00aa6e70_00603040);
      atexit(Dtor_00A7BFC0_00603040_00603040);
    }
    if (!(DAT_00b43e28_00603040_00603040 & 2)) {
      DAT_00b43e28_00603040_00603040 |= 2;
      new (&DAT_00b43e00_00603040_00603040) Str2_00603040(DAT_00aa6e6c_00603040);
      atexit(Dtor_00A7BFA0_00603040_00603040);
    }
    int pos;
    for (pos = out->f23(&DAT_00b43e14_00603040_00603040,0,1); pos != -1; pos = out->f23(&DAT_00b43e14_00603040_00603040,pos,1))
      out->f20(pos,&DAT_00b43e00_00603040_00603040);
    return ok;
  }
fail:
  out->f15(0);
  return ok;
}
#pragma code_seg()
