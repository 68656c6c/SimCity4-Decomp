#include <vector>
struct Strm_006F8C40 {
    virtual void v0_006F8C40(); virtual void v1_006F8C40(); virtual void v2_006F8C40(); virtual void v3(); virtual void v4();
    virtual bool SetBool(bool b);          // 0x14
    virtual void v6_006F8C40();
    virtual bool SetUint16(unsigned short v); // 0x1c
    virtual bool SetUint32(unsigned long v);  // 0x20
    virtual bool SetSize(unsigned long v);    // 0x24
    virtual void v10_006F8C40();
    virtual bool SetPair(unsigned long a, unsigned long b); // 0x2c
    virtual bool SetFloat32(float f);        // 0x30
};
struct Obj_006F8C40;
struct D60_006F8C40 { char d[0x60]; };
struct DX_006F8C40 { int d; };
struct D2_006F8C40 { char d[0x20]; };
bool G172W_006F8C40(Strm_006F8C40* s, Obj_006F8C40* o);
bool WriteRef_006F8C40(Strm_006F8C40* s, DX_006F8C40* p);
Strm_006F8C40& WriteD2_006F8C40(Strm_006F8C40& s, const D2_006F8C40& d);
Strm_006F8C40* WriteU8_006F8C40(Strm_006F8C40* s, unsigned char v);
struct B0_006F8C40 { virtual void a0_006F8C40(); int x; };
struct ISer_006F8C40 { virtual void QI_006F8C40(); virtual void AddRef(); virtual void Release(); virtual bool Write(Strm_006F8C40* s); };
struct Sim_006F8C40 : B0_006F8C40, ISer_006F8C40 {
    char unknown_0x0c[0x28];
    unsigned long f34;
    Obj_006F8C40* f38; Obj_006F8C40* f3c; Obj_006F8C40* f40;
    unsigned long f44;
    Obj_006F8C40* f48[3];
    Obj_006F8C40* f54;
    std::vector<Obj_006F8C40*> v58;
    std::vector<Obj_006F8C40*> v64;
    Obj_006F8C40* f70; Obj_006F8C40* f74;
    unsigned long f78;
    Obj_006F8C40* f7c[3];
    Obj_006F8C40* f88[3];
    unsigned long f94;
    float f98, f9c;
    bool fa0;
    unsigned long fa4;
    unsigned long fa8;
    char unknown_0xac[0x28];
    D60_006F8C40 dcc;
    D60_006F8C40 d134;
    char unknown_0x194[8];
    DX_006F8C40 x19c, x1a0, x1a4;
    std::vector<DX_006F8C40> v1a8;
    std::vector<DX_006F8C40> v1b4;
    DX_006F8C40 x1c0;
    char unknown_0x1c4[0x164];
    D2_006F8C40 d328;
    unsigned long f348, f34c;
    char unknown_0x350[0x78];
    unsigned char f3c8, f3c9;
    bool WriteX_006F8C40(Strm_006F8C40* s, D60_006F8C40* d);
    bool Write(Strm_006F8C40* s);
};
#pragma code_seg(".text$006F8C40")
bool Sim_006F8C40::Write(Strm_006F8C40* s)
{
    s->SetUint16(7);
    s->SetUint32(f34);
    G172W_006F8C40(s, f38);
    G172W_006F8C40(s, f3c);
    G172W_006F8C40(s, f40);
    s->SetUint32(f44);
    int i;
    for (i = 0; i < 3; i++)
        G172W_006F8C40(s, f48[i]);
    G172W_006F8C40(s, f54);
    unsigned j;
    s->SetSize(v58.size());
    for (j = 0; j < v58.size(); j++)
        G172W_006F8C40(s, v58[j]);
    s->SetSize(v64.size());
    for (j = 0; j < v64.size(); j++)
        G172W_006F8C40(s, v64[j]);
    G172W_006F8C40(s, f70);
    G172W_006F8C40(s, f74);
    s->SetUint32(f78);
    for (i = 0; i < 3; i++)
        G172W_006F8C40(s, f7c[i]);
    for (i = 0; i < 3; i++)
        G172W_006F8C40(s, f88[i]);
    s->SetFloat32(f98);
    s->SetFloat32(f9c);
    s->SetSize(f94);
    bool b = fa0 || f94 != 10;
    s->SetBool(b);
    s->SetUint32(fa4);
    WriteX_006F8C40(s, &dcc);
    WriteX_006F8C40(s, &d134);
    WriteRef_006F8C40(s, &x19c);
    WriteRef_006F8C40(s, &x1a0);
    WriteRef_006F8C40(s, &x1a4);
    s->SetSize(v1a8.size());
    for (j = 0; j < v1a8.size(); j++)
        WriteRef_006F8C40(s, &v1a8[j]);
    s->SetSize(v1b4.size());
    for (j = 0; j < v1b4.size(); j++)
        WriteRef_006F8C40(s, &v1b4[j]);
    WriteRef_006F8C40(s, &x1c0);
    WriteD2_006F8C40(*s, d328);
    s->SetPair(f348, f34c);
    s->SetUint32(fa8);
    WriteU8_006F8C40(s, f3c8);
    WriteU8_006F8C40(s, f3c9);
    return true;
}
#pragma code_seg()
