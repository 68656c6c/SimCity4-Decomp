struct G21L;
struct G21Sub { void F00809580(G21L **p); };
struct G21Lst { int x; G21Sub sub; };
struct G21L { int v; G21Lst *lst; void Release(); };
#pragma code_seg(".text$0045D5B0")
void G21L::Release()
{
    G21L *self;
    if (lst != 0) {
        self = this;
        lst->sub.F00809580(&self);
    }
    operator delete(this);
}
#pragma code_seg()
