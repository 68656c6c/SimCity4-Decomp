void __cdecl G13f7be480(void *p);
void __cdecl G13f5d99a0(void *, void *);

struct G13VT {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void s7(); };
struct G13W { char unknown_0x00[0xe8]; G13VT sub; bool GZOnMouseDownL(int, int, int); };
#pragma code_seg(".text$007BE6A0")
bool G13W::GZOnMouseDownL(int, int, int) { sub.s7(); G13f7be480(this); return false; }

struct G13Pat;
struct G13VP {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void s7(int) = 0; };
struct G13Pat { char unknown_0x00[0x2d0]; void *car; bool Check(G13VP *); bool Write(G13VP *); };
#pragma code_seg(".text$00543DB0")
bool G13Pat::Write(G13VP *s) { s->s7(2); bool r = Check(s); if (r) G13f5d99a0(s, car); return r; }

struct G13Rec { int a; int b; short c; char unknown_0x0e[2]; G13Rec(int, int, int, int, int); void Init(int, int, int, int, int); virtual void v0(); };
#pragma code_seg(".text$005D9B20")
G13Rec::G13Rec(int a1, int a2, int a3, int a4, int a5) { a = 0; b = 0; c = -1; Init(a1, a2, a3, a4, a5); }

#pragma code_seg()
