//@@block 00818DC0
















struct Tag_818DC0_00818DC0 { Tag_818DC0_00818DC0() {} };
struct Str_818DC0_00818DC0 {
  char *b, *e, *eos;
  Str_818DC0_00818DC0 *Assign(const char *f, const char *l, const Tag_818DC0_00818DC0 &t);
  Str_818DC0_00818DC0 &operator=(const Str_818DC0_00818DC0 &o) { if (&o != this) Assign(o.b, o.e, Tag_818DC0_00818DC0()); return *this; }
};
struct Pair_818DC0_00818DC0 {
  Str_818DC0_00818DC0 a, c;
  Pair_818DC0_00818DC0 &Op(const Pair_818DC0_00818DC0 &o);
};
#pragma code_seg(".text$00818DC0")
Pair_818DC0_00818DC0 &Pair_818DC0_00818DC0::Op(const Pair_818DC0_00818DC0 &o)
{
  a = o.a;
  c = o.c;
  return *this;
}







































































