template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};
struct U { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct A { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual int Kind() = 0; };
struct A2 : Fill<60> { virtual char Q(unsigned, U **) = 0; };
struct Tgt : Fill<50> { virtual char S50(A2 *) = 0; };
struct P {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0;
    virtual char S9(unsigned) = 0; virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual char S26(U *) = 0; char flag; Tgt *tg; char WriteVariant(A2 *a); };
#pragma code_seg(".text$005D1CE0")
char P::WriteVariant(A2 *a)
{
	char r;
	int k = ((A *)a)->Kind();
	if (k == 0x10) r = S9(0xa9bee9ac); else r = S9(0);
	if (r) {
		if (k == 0x10) {
			U *u;
			if (a->Q(0xe4fda3d4, &u)) {
				r = S26(u);
				u->Rel();
			} else r = S26(0);
		} else {
			r = tg->S50(a);
		}
	}
	if (!r) flag = 0;
	return r;
}





