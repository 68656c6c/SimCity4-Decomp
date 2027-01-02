#undef M
#define M(T,o) (*(T*)((char*)s + (o)))
struct Rn74 { unsigned Uint(unsigned); double Range(double, double); };
extern Rn74 DAT_00b4bc78;
struct Cell74 { float h; int p[8]; };
struct Grid74 { char p[0x18]; Cell74 *cells; };
struct Msg74 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Send(int, unsigned, int, int, int); };
extern Msg74 *DAT_00b43cb8;
struct Ob74 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Add(int, float *, int); };
struct On74 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char IsOn(); };
extern On74 *DAT_00b43cec;
struct Pl74 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Plant(float, float, int); };
extern Pl74 *DAT_00b43d60;
struct Br74 { char p[0x14]; unsigned char str; };
struct Sf74 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float Height(float, float); };
#pragma code_seg(".text$00745A40")
char __fastcall BrushFnFlora(Sf74 *s, int, unsigned cell, Br74 *b)
{
    if (b->str >= 10 && DAT_00b4bc78.Uint(100) <= 30) {
        if (M(Grid74 *,0x24)->cells[cell].h > 0.0f) {
            if (DAT_00b43cb8) {
                DAT_00b43cb8->Send(1, 0xaa62c9d5, 0, 0, 0);
                return 0;
            }
        } else {
            unsigned w = M(unsigned,0x38);
            unsigned x = cell % w;
            unsigned z = cell / w;
            if (x < M(unsigned,0x28) && z < M(unsigned,0x2c)) {
                float fx = (float)(int)x * 16.0f;
                float fz = (float)(int)z * 16.0f;
                float p[3];
                p[0] = (float)DAT_00b4bc78.Range(fx, 16.0f + fx);
                p[2] = (float)DAT_00b4bc78.Range(fz, fz + 16.0f);
                DAT_00b4bc78.Uint(M(unsigned,0x108));
                p[1] = s->Height(p[0], p[2]);
                M(Ob74 *,0x104)->Add(0, p, 0);
                if (DAT_00b43cec->IsOn())
                    DAT_00b43d60->Plant(p[0], p[2], 1);
            }
        }
    }
    return 0;
}
#pragma code_seg()



