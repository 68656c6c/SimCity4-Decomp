//@@block 00458D10
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G230I_X;
struct G230I_O {
    V1
    virtual void AddRef();
    virtual void Release();
    V1 V1
    virtual void M14(unsigned t);
    V4 V1 V1
    virtual void M30(G230I_X* x);
    V1 V1 V1
    virtual void M40(int v);
    V4
    virtual void M54(unsigned v);
    V4
    virtual void M68(unsigned v);
    V4 V1 V1
    virtual void M84(G230I_X* x);
};
struct G230I_Disp { V4 virtual void M10(G230I_O* o, int f); };
struct G230I_X {
    V4 V1 V1 V1
    virtual unsigned GetV();
    V16 V4 V4
    virtual bool Q80(int v);
    virtual void Post(unsigned id, unsigned x);
};
struct G230I_B { virtual void b0(); };
struct G230I_D : G230I_B, G230I_X { void Post(unsigned id, unsigned x); };
struct G230I_M { G230I_O* Ctor_009134D6(); };
void* G230I_New_009133DA(unsigned n);
extern G230I_Disp* DAT_00b23194;
extern G230I_Disp* DAT_00b43ccc;
#pragma code_seg(".text$00458D10")
void G230I_D::Post(unsigned id, unsigned x)
{
    G230I_X::Post(id, x);
    if (id == 0x99ef1142 || id == 0x99ef1143) {
        if (DAT_00b23194 == 0)
            DAT_00b23194 = DAT_00b43ccc;
        void* m = G230I_New_009133DA(0x2c);
        G230I_O* o = m ? ((G230I_M*)m)->Ctor_009134D6() : 0;
        if (o) o->AddRef();
        o->M14(id == 0x99ef1142 ? 0x8b8b2ced : 0x8b8b2cee);
        o->M30(this);
        o->M84(this);
        o->M40(Q80(4));
        o->M54(GetV());
        o->M68(x);
        DAT_00b23194->M10(o, 0);
        o->Release();
    }
}
#pragma code_seg()







