struct G228_St_005F7E50_005F7E50 {
 virtual void vfn_0x0();
 virtual void vfn_0x4();
 virtual void vfn_0x8();
 virtual void vfn_0xc();
 virtual void vfn_0x10();
 virtual void R8(unsigned char*);
 virtual void vfn_0x18();
 virtual void R16(unsigned short*);
 virtual void vfn_0x20();
 virtual void R32(unsigned*);
 virtual void vfn_0x28();
 virtual void vfn_0x2c();
 virtual void RF(float*);
 virtual void vfn_0x34();
 virtual void vfn_0x38();
 virtual void RS(void*);
 virtual void vfn_0x40();
 virtual void vfn_0x44();
 virtual bool End();
};
struct G228_005F7E50_005F7E50;
G228_St_005F7E50_005F7E50* __cdecl G228_Rd1_005F7E50_005F7E50(G228_St_005F7E50_005F7E50*, void*);
G228_St_005F7E50_005F7E50* __cdecl G228_Rd2_005F7E50_005F7E50(G228_St_005F7E50_005F7E50*, void*);
struct G228_005F7E50_005F7E50 {
 char unknown_0x00[0x5c]; char a5c[0x14]; float f70; char pad_0x74[0x80-0x74]; int i80; char a84[8]; char a8c[0xc]; char a98[4]; unsigned i9c;
 bool Pre_005F7E50(G228_St_005F7E50_005F7E50*);
 bool Read(G228_St_005F7E50_005F7E50* s);
};
#pragma code_seg(".text$005F7E50")
bool G228_005F7E50_005F7E50::Read(G228_St_005F7E50_005F7E50* s)
{
    G228_St_005F7E50_005F7E50* st = s;
    unsigned short ver;
    unsigned tmp;
    st->R16(&ver);
    if (Pre_005F7E50(st))
    {
        st->RS(a5c);
        if (ver < 3)
        {
            st->R32(&tmp);
        }
        G228_Rd1_005F7E50_005F7E50(st, a84);
        if (ver == 1)
        {
            st->R32(&tmp);
            f70 = (float)tmp;
        }
        else
        {
            st->RF(&f70);
        }
        st->RF((float*)&i80);
        G228_Rd1_005F7E50_005F7E50(st, a84);
        G228_Rd2_005F7E50_005F7E50(st, a8c);
        st->RF((float*)a98);
        {
            unsigned char by;
            st->R8(&by);
            i9c = by;
        }
    }
    return !st->End();
}
#pragma code_seg()






