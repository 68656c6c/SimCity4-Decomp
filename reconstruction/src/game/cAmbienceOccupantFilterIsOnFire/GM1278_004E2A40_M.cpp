//@@block 004E2A40









































































#pragma code_seg(".text$004E2A40")
struct I_004E2A40 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void *Props(); };
bool __cdecl GetPropVal_004E2A40(void *props, unsigned id, bool *out);
struct C_004E2A40 { int a; I_004E2A40 *p; bool ok; bool A(I_004E2A40 *n); };
bool C_004E2A40::A(I_004E2A40 *n)
{
    if (n == p) return ok;
    bool v;
    GetPropVal_004E2A40(n->Props(), 0x69dbebe1, &v);
    p = n;
    if (v) { ok = true; return true; }
    ok = false; return false;
}































