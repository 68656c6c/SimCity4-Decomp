inline void *operator new(unsigned, void *p) { return p; }
struct B0_328 { B0_328(); virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct __declspec(novtable) B1_328 { virtual void w0(); virtual void w1(); };
struct X328 : B0_328, B1_328 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct S328c { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void V8(int f); };
extern S328c *DAT_00b43db8;
struct cSC4ViewInputControlSignLabelDemolish_004D7710 { char unknown_0x00[4]; char fl; char unknown_0x05[7]; int f0c; int f10; char unknown_0x14[0x14]; X328 *x; bool Init(); void Fin(); };
#pragma code_seg(".text$004D7710")
bool cSC4ViewInputControlSignLabelDemolish_004D7710::Init()
{
    if (!fl) {
        f0c = 0xcbcc987e;
        f10 = 0x8bd4b428;
        X328 *p = (X328 *)::operator new(0xc);
        X328 *n;
        if (p) n = new (p) X328(); else n = 0;
        X328 *old = x;
        if (n != old) {
            if (n) n->AddRef();
            x = n;
            if (old) old->Release();
        }
        DAT_00b43db8->V8(1);
        Fin();
    }
    return true;
}
#pragma code_seg()




