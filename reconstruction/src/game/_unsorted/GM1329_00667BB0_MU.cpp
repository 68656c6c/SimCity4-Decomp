//@@block 00667BB0

struct G1329N_00667BB0_00667BB0 { int pad[2]; G1329N_00667BB0_00667BB0* l; G1329N_00667BB0_00667BB0* r; unsigned k1; unsigned k2; unsigned k3; };
struct G1329H_00667BB0_00667BB0 { G1329N_00667BB0_00667BB0* root; };
struct G1329K_00667BB0_00667BB0 { unsigned a; unsigned b; unsigned c; };
struct G1329T_00667BB0_00667BB0 {
  G1329H_00667BB0_00667BB0* h;
  G1329N_00667BB0_00667BB0* M(const G1329K_00667BB0_00667BB0* k);
};
inline bool G1329less_00667BB0_00667BB0(const G1329N_00667BB0_00667BB0* n, const G1329K_00667BB0_00667BB0* k)
{
  if (n->k1 != k->a) return n->k1 < k->a;
  if (n->k2 != k->b) return n->k2 < k->b;
  return n->k3 < k->c;
}
#pragma code_seg(".text$00667BB0")
G1329N_00667BB0_00667BB0* G1329T_00667BB0_00667BB0::M(const G1329K_00667BB0_00667BB0* k)
{
  G1329N_00667BB0_00667BB0* res = (G1329N_00667BB0_00667BB0*)h;
  G1329N_00667BB0_00667BB0* n = *(G1329N_00667BB0_00667BB0**)((char*)h + 4);
  while (n) {
    if (!G1329less_00667BB0_00667BB0(n, k)) {
      res = n;
      n = n->l;
    } else {
      n = n->r;
    }
  }
  return res;
}
#pragma code_seg()













