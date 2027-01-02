typedef unsigned int u32;
struct PP { u32 a, b; u32 M(u32); };
struct B82B1E0 { char p[0x2c]; u32 f; PP *F(PP *o); };
#pragma code_seg(".text$0082B1E0")
PP *B82B1E0::F(PP *o) { u32 v = f; o->a = v; o->b = o->M(v); return o; }
#pragma code_seg()
