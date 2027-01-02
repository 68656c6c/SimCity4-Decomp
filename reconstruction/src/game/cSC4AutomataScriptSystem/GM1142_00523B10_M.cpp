#define M(T,o) (*(T*)((char*)this+(o)))
struct Tm { int d[6]; Tm(int); void SetUnits(int); void Start(); void Stop(); void Elapsed(float*); void Dtor(); };
struct Lua { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void f10(); };
struct Str { int* vt; char* b; char* e; char* c; int r; };
extern int VT_a80810;
int FUN_005fba20(Lua*, unsigned, int);
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
void FUN_0090f574(Str*, const char*, ...);
struct Sys {
  char pad_u1[0x18]; Lua* lua; char q[0x48 - 0x1c]; char busy;
  bool InitScripts(); bool A(); bool B(); bool C(); bool D(); bool E(); bool F(); void H(); void I();
  bool ExecuteScripts();
};
#pragma code_seg(".text$00523B10")
bool Sys::ExecuteScripts()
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
      char* m = (char*)RZSTLAlloc(8);
      s.b = m;
      s.e = m;
      s.c = m + 8;
      *m = 0;
      s.vt = &VT_a80810;
      s.r = 0;
      FUN_0090f574(&s, "Error code %d executing automata _config.lua script!", rc);
      s.vt = &VT_a80810;
      if (s.b) RZSTLFree(s.b);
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






