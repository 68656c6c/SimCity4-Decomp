//@@block 0069B5D0

#pragma code_seg(".text$0069B5D0")
void G1278Destroy_0069B5D0(void *f, void *l, char *tag);
void G1278F_0069B5D0(void *p);
struct G1278V_0069B5D0 {
  void *b, *e, *c;
  ~G1278V_0069B5D0() { char tg; G1278Destroy_0069B5D0(b, e, &tg); if (b) G1278F_0069B5D0(b); }
};
struct G1278N_0069B5D0 { G1278N_0069B5D0 *next; int pad[6]; G1278V_0069B5D0 v; };
struct G1278T_0069B5D0 {
  int pad;
  G1278N_0069B5D0 **b0;
  G1278N_0069B5D0 **b1;
  int pad2;
  int size;
  void Fn_0069B5D0();
};
void G1278T_0069B5D0::Fn_0069B5D0()
{
    for (unsigned i = 0; i < (unsigned)(b1 - b0); i++) {
        G1278N_0069B5D0 *cur = b0[i];
        while (cur) {
            G1278N_0069B5D0 *next = cur->next;
            cur->v.G1278V_0069B5D0::~G1278V_0069B5D0();
            G1278F_0069B5D0(cur);
            cur = next;
        }
        b0[i] = 0;
    }
    size = 0;
}
#pragma code_seg()





