//@@block 005FF160
struct G130V_005FF160 {
    int b, e, c;
    G130V_005FF160 *Copy_005FEA70(G130V_005FF160 *src);
    void Dtor_005FF0C0();
};
struct G130H_005FF160 {
    int pad[2];
    int b, e, c;
    void CompactProperties();
};
inline void Swap_5FF(int &a, int &b) { int t = a; a = b; b = t; }
#pragma code_seg(".text$005FF160")
void G130H_005FF160::CompactProperties()
{
    G130V_005FF160 *p = (G130V_005FF160 *)&b;
    if (((e - p->b) ^ (p->c - b)) & 0xfffffff8)
    {
        G130V_005FF160 t;
        G130V_005FF160 *q = t.Copy_005FEA70(p);
        Swap_5FF(q->b, p->b);
        Swap_5FF(q->e, p->e);
        Swap_5FF(q->c, p->c);
        t.Dtor_005FF0C0();
    }
}
#pragma code_seg()




