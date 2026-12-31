struct S8ab0_00448AB0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool R16(unsigned short*); virtual void vfn_0x20(); virtual bool R32(unsigned*);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool Err(); };
struct Res8ab0_00448AB0 { void* cur; void* ht; bool ok; };
struct H8ab0_00448AB0 { int a, b, c, d; unsigned n; void Resize(unsigned); void* Insert(Res8ab0_00448AB0* out, void** v); };
bool __cdecl FUN_005d9730_00448AB0(S8ab0_00448AB0*, unsigned, void**, int);
struct C8ab0_00448AB0 { char unknown_0x00[0xc0]; H8ab0_00448AB0 h[1]; bool Load(S8ab0_00448AB0* s); };
#pragma code_seg(".text$00448AB0")
bool C8ab0_00448AB0::Load(S8ab0_00448AB0* s)
{
    unsigned short ver;
    s->R16(&ver);
    if (ver != 1)
        return false;
    int i = 4;
    do {
        unsigned cnt;
        s->R32(&cnt);
        for (unsigned j = 0; j < cnt; j++) {
            void* obj = 0;
            FUN_005d9730_00448AB0(s, 0x452294aa, &obj, 0);
            if (obj) {
                h[j].Resize(h[j].n + 1);
                Res8ab0_00448AB0 out;
                h[j].Insert(&out, &obj);
            }
        }
    } while (--i);
    return !s->Err();
}
#pragma code_seg()















