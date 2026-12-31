struct C_756 { int h; char pad_u1[0x20]; };
struct VX_756 { int a; int h; char pad_u2[0x18]; };
struct Rc_756 { int x0, y0, x1, y1; };
struct Ter_756 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual float H29(); char pad_u3[0x68]; C_756* m6c; };
extern int g_756_b4c74c, g_756_b4c748, g_756_b4c744;
extern VX_756* g_756_b4c758;
void __cdecl Edge_756(int, int, int, float);
struct X_756 { char pad_u4[0x20]; Ter_756* m20; void F(Rc_756*); };
#pragma code_seg(".text$007569F0")
void X_756::F(Rc_756* r)
{
    Ter_756* t = m20;
    C_756* cells = t->m6c;
    float hh = t->H29();
    for (int y = r->y0; y <= r->y1; y++) {
        int x = r->x0;
        int idx = g_756_b4c74c * y + x;
        for (; x <= r->x1; x++, idx++) {
            C_756* c = &cells[idx];
            g_756_b4c758[idx].h = c->h;
            if (y == g_756_b4c748) Edge_756(0, x, c->h, hh);
            if (x == g_756_b4c744) Edge_756(1, g_756_b4c748 - y, c->h, hh);
            if (y == 0) Edge_756(2, g_756_b4c744 - x, c->h, hh);
            if (x == 0) Edge_756(3, y, c->h, hh);
        }
    }
}
#pragma code_seg()



