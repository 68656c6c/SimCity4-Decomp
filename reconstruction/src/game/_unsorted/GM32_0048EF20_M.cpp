struct R32 { virtual void v0(); virtual void AddRef(); };
struct S32 { R32 *p; char flag; S32 *F48EF20(R32 *q, char b); };
#pragma code_seg(".text$0048EF20")
S32 *S32::F48EF20(R32 *q, char b) { p = 0; if (q) { q->AddRef(); p = q; } flag = b; return this; }
#pragma code_seg()
