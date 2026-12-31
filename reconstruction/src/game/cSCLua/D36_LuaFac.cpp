// NEAR MISSES in cSCLua's Lua interface. GetN 0x880570: the original has two copies of the
// tail (the failure path reloads idx from its argument slot) and schedules mov edi,eax after
// the SetTop argument setup; every tail shape tried (merged r, early returns) differs.
// ToDataRegistryNode/820: the original keeps 0 in ebx across the virtual call (xor ebx,ebx before it).
// Methods of cSCLua's Lua-interface (this = object+0x40) that forward to the Lua
// base object at +8 (this - 0x38); names inferred.

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

struct LuaObjIface {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
	virtual int m28(int) = 0;
	virtual int m2c(int) = 0;
	virtual bool m30(int) = 0;
	virtual bool m34(int) = 0;
};

struct Factory2 : Fill<0x12C / 4>
{
	virtual int m12c(LuaObjIface *a, int b) = 0;
	int ToDataRegistryNode(LuaObjIface *o, int b);   // 0x008807D0
	int ToDataRegistryValue(LuaObjIface *o, int b);   // 0x00880820
};


#pragma code_seg(".text$008807D0")
int Factory2::ToDataRegistryNode(LuaObjIface *o, int b)
{
	int r = 0;
	int x = this->m12c(o, b);
	if (o && o->m30(x) && o->m34(x))
		r = o->m28(x);
	return r;
}

#pragma code_seg(".text$00880820")
int Factory2::ToDataRegistryValue(LuaObjIface *o, int b)
{
	int r = 0;
	int x = this->m12c(o, b);
	if (o && o->m30(x))
		r = o->m2c(x);
	return r;
}

#pragma code_seg()
