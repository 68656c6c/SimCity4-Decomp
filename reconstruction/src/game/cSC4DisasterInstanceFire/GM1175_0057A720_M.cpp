//@@block 0057A720
typedef unsigned int u32;
struct G195Sa_0057A720 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int Create(u32 clsid, u32 iid, void *out); };
struct G195Sb_0057A720 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct G195Hold_0057A720 { G195Sb_0057A720 *p; void F00411870(); };
G195Sa_0057A720 *__cdecl GetSrv_8793EC();
extern G195Sb_0057A720 *g_B207E4;
struct G195E_0057A720 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G195Node_0057A720 { G195Node_0057A720 *next, *prev; G195E_0057A720 *val; };
struct G195T_0057A720 {
    char pad_0xad[0xec];
    G195Node_0057A720 *head;
    void Proc_005796E0(G195E_0057A720 *e);
    void F();
};
#pragma code_seg(".text$0057A720")
void G195T_0057A720::F()
{
    int i = 0;
    G195Node_0057A720 * c_85 = *(G195Node_0057A720 * volatile*)&head;
    G195Node_0057A720 *h0 = c_85;
    if (h0->next == h0)
    {
        return;
    }
    do
    {
        G195Node_0057A720 *n = head->next;
        G195E_0057A720 *e;
        e = n->val;
        Proc_005796E0(e);
        e->Release();
        G195Node_0057A720 *nx = n->next;
        G195Node_0057A720 *pv = n->prev;
        pv->next = nx;
        nx->prev = pv;
        if (g_B207E4 == 0)
        {
            G195Hold_0057A720 loc;
            loc.p = g_B207E4;
            G195Sa_0057A720 *s = GetSrv_8793EC();
            if (s != 0)
            {
                s->Create(0x3ae4bea3, 0x3ae4beab, &loc);
            }
            g_B207E4 = loc.p;
            loc.F00411870();
        }
        g_B207E4->Free(n);
    }
    while (++i <= 4 && head->next != head);
}
#pragma code_seg()




