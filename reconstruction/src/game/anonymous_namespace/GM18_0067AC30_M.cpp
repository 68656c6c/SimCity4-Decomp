struct G18P;
void __cdecl EvalCharConst_0067ABC0(G18P *, int);
double __cdecl FUN_0067ba40(G18P *);
#pragma code_seg(".text$0067AC30")
double __cdecl G18Eval(G18P *p)
{
  EvalCharConst_0067ABC0(p, 0x28);
  double d = FUN_0067ba40(p);
  EvalCharConst_0067ABC0(p, 0x29);
  return d;
}
#pragma code_seg()
