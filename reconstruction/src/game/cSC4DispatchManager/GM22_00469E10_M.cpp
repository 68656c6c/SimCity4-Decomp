struct G22Pl { virtual void s0(); virtual void s1(); virtual void Del(); virtual void s3(); virtual void s4(); virtual void Done(); };
struct G22Dm { char unknown_0x00[0x30]; G22Pl **b; G22Pl **e; void ClearAvailablePylonList(); };
#pragma code_seg(".text$00469E10")
void G22Dm::ClearAvailablePylonList()
{
    while (b != e) {
        G22Pl *x = e[-1];
        if (x) {
            x->Done();
            x->Del();
        }
        e--;
    }
}
#pragma code_seg()
