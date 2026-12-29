//@@block 00562AC0
#define F_00562AC0(T,o) (*(T*)((char*)this+(o)))
void* FUN_0090cf54_00562AC0(unsigned);
void FUN_0090cf63_00562AC0(void*);
extern char PTR_FUN_00a80810_00562AC0;
struct SStr_00562AC0 { char* b; char* e; char* c;
  void FUN_00408a70(char*,char*,void*);
  void FUN_004081d0(char*,char*,void*); };
struct RStr_00562AC0 { void* vt; SStr_00562AC0 s; int x;
  __forceinline RStr_00562AC0() { s.b = 0; s.e = 0; s.c = 0; char* p = (char*)FUN_0090cf54_00562AC0(8); s.b = p; s.e = p; s.c = p + 8; *p = 0; vt = &PTR_FUN_00a80810_00562AC0; x = 0; }
  __forceinline ~RStr_00562AC0() { vt = &PTR_FUN_00a80810_00562AC0; if (s.b) FUN_0090cf63_00562AC0(s.b); } };
void FUN_0090f574_00562AC0(RStr_00562AC0*, const char*, ...);
struct K_00562AC0 { int a, b, c; };
struct VK_00562AC0 { K_00562AC0 *b, *e, *c; bool empty() const { return b == e; } K_00562AC0 &front() { return *b; } K_00562AC0 *begin() { return b; } K_00562AC0 *end() { return e; } };
struct cSC4Vehicle_00562AC0 {
  RStr_00562AC0* GetDebugExtraText_00553CF0_00562AC0();
  RStr_00562AC0* GetDebugExtraText();
  __forceinline K_00562AC0* Front_00562AC0() { return F_00562AC0(K_00562AC0*,0xc0); }
};
#pragma code_seg(".text$00562AC0")
RStr_00562AC0* cSC4Vehicle_00562AC0::GetDebugExtraText()
{
  static RStr_00562AC0 text;
  K_00562AC0 k;
  k.a = 0; k.b = 0; k.c = 0;
  if (!F_00562AC0(VK_00562AC0,0xc0).empty()) k = F_00562AC0(VK_00562AC0,0xc0).front();
  RStr_00562AC0* r = GetDebugExtraText_00553CF0_00562AC0();
  SStr_00562AC0* src = r ? &r->s : 0;
  char al;
  if (src != &text.s)
    text.s.FUN_00408a70(src->b, src->e, &al);
  RStr_00562AC0 tmp;
  FUN_0090f574_00562AC0(&tmp, " model:0x%8x 0x%8x 0x%8x", k.a, k.b, k.c);
  text.s.FUN_004081d0(tmp.s.b, tmp.s.e, &al);
  return &text;
}
#pragma code_seg()











