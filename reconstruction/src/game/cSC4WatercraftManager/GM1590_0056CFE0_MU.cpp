//@@block 0056CFE0
struct G90O_0056CFE0_0056CFE0 { virtual void v0_0056CFE0(); virtual void AddRef(); virtual void Release(); };
struct G90A_0056CFE0_0056CFE0 { G90O_0056CFE0_0056CFE0 *mp;
  operator G90O_0056CFE0_0056CFE0 *() const { return mp; }
  void Reset() { G90O_0056CFE0_0056CFE0 *t = mp; if (t) { mp = 0; t->Release(); } } };
struct G90N_0056CFE0_0056CFE0 { G90N_0056CFE0_0056CFE0 *next; G90O_0056CFE0_0056CFE0 *key; G90A_0056CFE0_0056CFE0 val; };
struct G90W_0056CFE0_0056CFE0 { char pad_0xad[0xa90]; G90N_0056CFE0_0056CFE0 **b0; G90N_0056CFE0_0056CFE0 **b1; void Done(G90O_0056CFE0_0056CFE0 *k, G90O_0056CFE0_0056CFE0 *v); };
#pragma code_seg(".text$0056CFE0")
void G90W_0056CFE0_0056CFE0::Done(G90O_0056CFE0_0056CFE0 *k, G90O_0056CFE0_0056CFE0 *v)
{
    if (k)
    {
        k->AddRef();
    }
    unsigned n = (unsigned)k % (unsigned)(b1 - b0);
    G90N_0056CFE0_0056CFE0 *p = (*(G90N_0056CFE0_0056CFE0 ** volatile *)&b0)[n];
    while (p && p->key != k)
    {
        p = p->next;
    }
    if (k)
    {
        k->Release();
    }
    if (p && p->val == v)
    {
        p->val.Reset();
    }
}
#pragma code_seg()




