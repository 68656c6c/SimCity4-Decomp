#define QP_(a,b) a##b
#define QP(a,b) QP_(a,b)
#define Q1 virtual void QP(qslot,__COUNTER__)();
#define Q2 Q1 Q1
#define Q4 Q2 Q2
#define Q8 Q4 Q4
#define Q16 Q8 Q8
#define Q32 Q16 Q16
#define Q64 Q32 Q32
#define FLD(T,p,o) (*(T*)((char*)(p)+(o)))
struct I69c { Q64 Q4 Q1 virtual void f(); };
struct I7c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void f(int); };
struct I2c1 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f(int); };
struct I2c { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f(); };
struct I5c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char f(); };
struct I56c { Q32 Q16 Q8 virtual int f(); };
struct I111c { Q64 Q32 Q8 Q4 Q2 Q1 virtual void f(int); };
struct I108c { Q64 Q32 Q8 Q4 virtual void f(); };
struct I70c { Q64 Q4 Q2 virtual void f(int); };
struct I71c { Q64 Q4 Q2 Q1 virtual void f(int); };
struct I127c { Q64 Q32 Q16 Q8 Q4 Q2 Q1 virtual void f(); };
struct I98c { Q64 Q32 Q2 virtual void f(); };
struct I11c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void f(unsigned, int, int, int, int); };
struct LN842 { LN842 *next, *prev; I2c *v; };
struct LB842 { LN842 *head; void Clear_00473ec0(); };
struct Occ842 { char Shutdown_005e8980(); };
I11c *__cdecl SSP_00913c9e();
struct AU842 { char Shutdown(); };
#pragma code_seg(".text$0050BA50")
char AU842::Shutdown()
{
    ((I69c*)this)->f();
    void *a = (char*)this + 0x18c;
    ((I7c*)a)->f(1);
    ((I2c1*)a)->f(0);
    void *b = (char*)this + 4;
    if (((I5c*)b)->f()) {
        ((I111c*)this)->f(((I56c*)this)->f());
        ((I108c*)this)->f();
        I2c *p = FLD(I2c*, this, 0xb0);
        if (p) { FLD(void*, this, 0xb0) = 0; p->f(); }
        if (FLD(unsigned char, this, 0x33) & 1) ((I70c*)this)->f(0);
        if (FLD(unsigned char, this, 0x33) & 2) ((I71c*)this)->f(0);
        ((I127c*)this)->f();
        ((I98c*)this)->f();
        LB842 *l = &FLD(LB842, this, 0x188);
        for (LN842 *n = l->head->next; n != l->head; n = n->next) {
            I2c *q = n->v;
            if (q) { n->v = 0; q->f(); }
        }
        l->Clear_00473ec0();
        p = FLD(I2c*, this, 0x98);
        if (p) { FLD(void*, this, 0x98) = 0; p->f(); }
        FLD(int, this, 0x84) = 0;
        FLD(int, this, 0x7c) = 0;
        FLD(int, this, 0x88) = 0;
        if (FLD(int, this, 0x1d4)) {
            SSP_00913c9e()->f(0x6a451908, FLD(int, this, 0x1d4), 0, 0, 0);
        }
        FLD(int, this, 0x1d4) = 0;
        ((Occ842*)b)->Shutdown_005e8980();
    }
    return 1;
}
#pragma code_seg()




