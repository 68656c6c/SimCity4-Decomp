void __cdecl G97F_Free_0090CF63(void *p);
struct G97F_Str_00456AB0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();  virtual void V28(int x); };
struct G97F_N456AB0_00456AB0 { G97F_N456AB0_00456AB0 *next; G97F_N456AB0_00456AB0 *prev; G97F_Str_00456AB0 data; };
struct G97F_00456AB0 { void Erase(G97F_N456AB0_00456AB0 **out, G97F_N456AB0_00456AB0 *it); };
#pragma code_seg(".text$00456AB0")
void G97F_00456AB0::Erase(G97F_N456AB0_00456AB0 **out, G97F_N456AB0_00456AB0 *it)
{
    G97F_N456AB0_00456AB0 *p = it->prev;
    G97F_N456AB0_00456AB0 *n = it->next;
    p->next = n;
    n->prev = p;
    it->data.V28(0);
    G97F_Free_0090CF63(it);
    G97F_N456AB0_00456AB0 ** c_30 = *(G97F_N456AB0_00456AB0 ** volatile*)&out;
    *c_30 = n;
}
#pragma code_seg()
