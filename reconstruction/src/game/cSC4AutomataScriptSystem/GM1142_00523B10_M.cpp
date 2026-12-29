//@@block 00523B10
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define M(T,o) (*(T*)((char*)this+(o)))
struct Tm { int d[6]; Tm(int); void SetUnits(int); void Start(); void Stop(); void Elapsed(float*); void Dtor(); };
struct Lua { V1 V1 virtual void Release(); V1 virtual void f10(); };
struct Str { int* vt; char* b; char* e; char* c; int r; };
extern int VT_a80810;
int FUN_005fba20(Lua*, unsigned, int);
char* FUN_0090cf54(int);
void FUN_0090cf63(void*);
void FUN_0090f574(Str*, const char*, ...);
struct Sys {
  char pad_u1[0x18]; Lua* lua; char q[0x48 - 0x1c]; char busy;
  bool InitScripts(); bool A(); bool B(); bool C(); bool D(); bool E(); bool F(); void H(); void I();
  bool Exec();
};
#pragma code_seg(".text$00523B10")
bool Sys::Exec()
{
  bool r = 0;
  Tm tm(4);
  tm.SetUnits(4);
  tm.Start();
  if (InitScripts()) {
    r = 1;
    int rc = FUN_005fba20(lua, 0x4a5e8f3f, 0);
    if (rc == 0) {
      r = A() && B() && C() && D() && E() && F();
      H();
      I();
    } else {
      Str s;
      s.b = 0;
      s.e = 0;
      s.c = 0;
      char* m = FUN_0090cf54(8);
      s.b = m;
      s.e = m;
      s.c = m + 8;
      *m = 0;
      s.vt = &VT_a80810;
      s.r = 0;
      FUN_0090f574(&s, "Error code %d executing automata _config.lua script!", rc);
      s.vt = &VT_a80810;
      if (s.b) FUN_0090cf63(s.b);
    }
    busy = 0;
    if (lua) {
      lua->f10();
      Lua* l = lua;
      if (l) {
        lua = 0;
        l->Release();
      }
    }
  }
  float el = 0;
  tm.Stop();
  tm.Elapsed(&el);
  tm.Dtor();
  return r;
}
#pragma code_seg()






