typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)


struct G1264L_008041C0 {
  virtual void s0(); virtual void AddRef(); virtual void Release();
  G1264L_008041C0 *Ctor_00802900();
};
struct G1264C_008041C0 {
  virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
  virtual char Do(int a, void *b);
  bool Run(int a, G1264L_008041C0 **out);
};
#pragma code_seg(".text$008041C0")
bool G1264C_008041C0::Run(int a, G1264L_008041C0 **out)
{
    void *p = operator new(0x20);
    G1264L_008041C0 *l;
    if (p)
    {
        l = ((G1264L_008041C0 *)p)->Ctor_00802900();
    }
    else
    {
        l = 0;
    }
    l->AddRef();
    if (Do(a, (char *)l + 4))
    {
        *out = l;
        return true;
    }
    l->Release();
    return false;
}
#pragma code_seg()





