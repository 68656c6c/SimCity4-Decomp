//@@block 008040E0
 typedef unsigned short wchar_t;
#define true 1
#define false 0
void *FUN_00801b00(unsigned n);
struct Q { int *p; int v; };
struct L84 {
  virtual void s0(); virtual void AddRef(); virtual void Release();
  char pad_0xad[0x1c]; Q *f20;
  L84 *Ctor_00802950(int k);
  void SetModel(struct C84 *m);
};
struct C84 {
  virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
  virtual char Do(int a, void *b);
  bool Run(int a, int *out);
};
#pragma code_seg(".text$008040E0")
bool C84::Run(int a, int *out)
{
    void *p = FUN_00801b00(0xa4);
    L84 *l;
    if (p)
    {
        l = ((L84 *)p)->Ctor_00802950(1);
    }
    else
    {
        l = 0;
    }
    l->AddRef();
    void * a_13 = (char *)l + 4;
    if (Do(a, a_13))
    {
        l->SetModel(this);
        *out = (int)l + 0x20 + *(int *)((char *)l->f20 + 4);
        return true;
    }
    l->Release();
    return false;
}
#pragma code_seg()




