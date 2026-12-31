struct S_005ECE90 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void M10(unsigned char v); virtual void M14(unsigned char v); virtual void vfn_0x18(); virtual void M1c(int v); virtual void vfn_0x20(); virtual void M24(int v);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual unsigned char M48(); };
struct X_005ECE90 { int a, b; char s1[0x10]; char s2[0x10]; };
struct T_005ECE90 {
    char unknown_0x00[0x30]; char s30[12]; char s3c[12]; X_005ECE90 *f48; int f4c; unsigned short f50; unsigned char f52, f53, f54, f55, f56, f57, f58;
    bool Q_005e8cd0(S_005ECE90 *s);
    bool Write(S_005ECE90 *s);
};
extern int *DAT_00b231a4;
void __cdecl FUN_005da580(S_005ECE90 *s, void *o);
void __cdecl FUN_005d9fd0(S_005ECE90 *s, bool b);
void __cdecl FUN_005da1a0(S_005ECE90 *s, void *o);
#pragma code_seg(".text$005ECE90")
bool T_005ECE90::Write(S_005ECE90 *s)
{
    s->M1c(6);
    if (Q_005e8cd0(s)) {
        s->M24(DAT_00b231a4[f50]);
        FUN_005da580(s, s30);
        FUN_005da580(s, s3c);
        s->M10(f55);
        s->M14(f57);
        s->M14(f52);
        s->M14(f53);
        bool p = f48 != 0;
        FUN_005d9fd0(s, p);
        if (p) {
            s->M24(f48->a);
            s->M24(f48->b);
            FUN_005da1a0(s, f48->s1);
            FUN_005da1a0(s, f48->s2);
        }
        s->M14(f56);
        s->M14(f58);
        s->M24(f4c);
        s->M14(f54);
    }
    return !s->M48();
}
#pragma code_seg()

