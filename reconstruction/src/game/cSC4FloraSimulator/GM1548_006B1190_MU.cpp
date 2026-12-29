//@@block 006B1190
struct G128U_006B1190_006B1190 { virtual void v0_006B1190(); virtual void AddRef(); virtual void Release(); };
struct G128N_006B1190_006B1190 { G128N_006B1190_006B1190 *next; G128N_006B1190_006B1190 *prev; G128U_006B1190_006B1190 *val; };
struct G128I_006B1190_006B1190 { G128N_006B1190_006B1190 *n; G128I_006B1190_006B1190(G128N_006B1190_006B1190 *x) : n(x) {} G128I_006B1190_006B1190(const G128I_006B1190_006B1190 &o) : n(o.n) {} };
struct G128R_006B1190_006B1190 {
  G128U_006B1190_006B1190 *p;
  G128R_006B1190_006B1190(G128U_006B1190_006B1190 *x) : p(x) { if (p) p->AddRef(); }
  ~G128R_006B1190_006B1190() { if (p) p->Release(); }
};
inline G128N_006B1190_006B1190 *Find_006B1190_006B1190(G128N_006B1190_006B1190 *f, G128N_006B1190_006B1190 *l, const G128R_006B1190_006B1190 &r)
{
  while (f != l && f->val != r.p)
    f = f->next;
  return f;
}
struct G128L_006B1190_006B1190 { G128N_006B1190_006B1190 *head; G128I_006B1190_006B1190 Erase(G128I_006B1190_006B1190 it); };
struct G128F_006B1190_006B1190 {
  char pad_0xad[0xa4]; G128L_006B1190_006B1190 lst;
  void DoOccupantRemoved(G128U_006B1190_006B1190 *occ, unsigned id);
};
#pragma code_seg(".text$006B1190")
void G128F_006B1190_006B1190::DoOccupantRemoved(G128U_006B1190_006B1190 *occ, unsigned id)
{
    if (id == 0x74758926 && lst.head->next != lst.head)
    {
        G128N_006B1190_006B1190 *n = Find_006B1190_006B1190(lst.head->next, lst.head, G128R_006B1190_006B1190(occ));
        if (n != lst.head)
        {
            occ->Release();
            lst.Erase(G128I_006B1190_006B1190(n));
        }
    }
}
#pragma code_seg()



