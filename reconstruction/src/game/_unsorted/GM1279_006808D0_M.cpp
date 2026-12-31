

struct G62n_006808D0 { virtual void v00();virtual void v01();virtual void v02();virtual void v03(); virtual unsigned Id(); };
struct G62o_006808D0 { char unknown_0x00[0x30]; bool f30; bool Fn(G62n_006808D0 *o); };
#pragma code_seg(".text$006808D0")
bool G62o_006808D0::Fn(G62n_006808D0 *o)
{
    if (o->Id() != 0x6ae76406)
        return false;
    f30 = true;
    return true;
}
#pragma code_seg()




