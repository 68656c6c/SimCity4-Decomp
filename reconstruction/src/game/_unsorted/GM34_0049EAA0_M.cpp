void __cdecl Free90cf63(void*);
struct Nd { Nd *n, *p; };
struct F49EAA0 { void F(Nd **out, Nd *nd); };
#pragma code_seg(".text$0049EAA0")
void F49EAA0::F(Nd **out, Nd *nd) { Nd *pv = nd->p; Nd *nx = nd->n; pv->n = nx; nx->p = pv; Free90cf63(nd); *out = nx; }
#pragma code_seg()
