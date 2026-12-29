//@@block 006F4E10
struct R412_006F4E10 { int c, d, e, f; bool Bad() const { return c > 0 || d > 0 || e < 0 || f < 0; } }; struct Sub412t_006F4E10 { char st; int a, b; int pad; R412_006F4E10 r; bool G_006F4E10(int *x, int *y); __forceinline void Next(int *x, int *y) { if (!G_006F4E10(x, y)) { a = 0; b = 0; st = 0; if (r.Bad()) st = 2; G_006F4E10(x, y); } } };
struct D412t_006F4E10 {
    char pad[0x14];
    signed char state;
    char pad_0xad2[3];
    Sub412t_006F4E10 s;
    void H(int a, int b);
    void F(int);
};
#pragma code_seg(".text$006F4E10")
void D412t_006F4E10::F(int)
{
    switch (state)
    {
    case 1:
        state = 2;
        break;
    case 2:
    {
        int x, y;
        s.Next(&x, &y);
        H(x, y);
        break;
    }
    }
}
#pragma code_seg()




