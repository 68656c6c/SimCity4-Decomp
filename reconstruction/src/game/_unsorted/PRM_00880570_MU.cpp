// NEAR MISSES in cSCLua's Lua interface. GetN 0x880570: the original has two copies of the
// tail (the failure path reloads idx from its argument slot) and schedules mov edi,eax after
// the SetTop argument setup; every tail shape tried (merged r, early returns) differs.
// Method7D0_00880570/820: the original keeps 0 in ebx across the virtual call (xor ebx,ebx before it).
// Methods of cSCLua's Lua-interface (this = object+0x40) that forward to the Lua
// base object at +8 (this - 0x38); names inferred.

template <int N> struct Idx_00880570 {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_00880570<N>) = 0; };
template <> struct Fill<0> {};

// the Lua base object (+8): thiscall members bound by address
struct LuaB_00880570 : Fill<0x74 / 4>
{
	virtual bool IsTableV_00880570(int idx) = 0;   // +0x74
	bool IsTable(int idx);                // 0x008B72A0
	int GetTop();                         // 0x008B6DF0
	void PushValue(int idx);              // 0x008B6E80
	void GetField(const char *name);      // 0x008B8280
	bool IsFunction(int idx);             // 0x008B7240
	void Insert(int idx);                 // 0x008B6FC0
	int CallProtected(int nargs, int nres, int errfn, int pop);   // 0x008B8F30
	double ToNumber(int idx);             // 0x008B7690
	void SetTop(int idx);                 // 0x008B6E30
	int Yield_00880570();                          // 0x008B8340
	void PushGlobalKey_00880570(void *k);          // 0x008B79B0
	void PushIndexed_00880570(int idx);            // 0x008B7B90
	void *ToUserData_00880570(int idx);            // 0x008B7830
};

struct LuaObjIfaceB_00880570 : Fill<0x30 / 4>
{
	virtual bool m30_00880570(void *) = 0;
};

struct LuaIface40_00880570
{
	int Method480_00880570(int unused);                         // 0x00880480
	int Method490_00880570(int a, int b);                   // 0x00880490
	int GetN(int idx);                             // 0x00880570
	void *ToTypedUserData_00880570(LuaObjIfaceB_00880570 *o, int idx);   // 0x00880760
};

#pragma code_seg(".text$00880570")
int LuaIface40_00880570::GetN(int idx)
{
    int top;
    LuaB_00880570 *b = (LuaB_00880570 *)((char *)this - 0x38);
    int r;
    if (b->IsTable(idx))
    {
        top = b->GetTop();
        b->PushValue(idx);
        b->PushValue(-1);
        b->GetField("getn");
        if (b->IsFunction(-1))
        {
            b->Insert(-3);
            if (!b->CallProtected(1, 1, 0, 1))
            {
                r = (int)b->ToNumber(-1);
            }
        }
        b->SetTop(top);
        return r;
        r = idx;
    }
    return 0;
}
#pragma code_seg()
