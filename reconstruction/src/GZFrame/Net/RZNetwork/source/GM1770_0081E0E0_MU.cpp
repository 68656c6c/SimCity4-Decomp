struct Tag830_0081E0E0 {};
struct SStr830_0081E0E0 { char *b, *e, *c; void FUN_00408420(const char *, const char *, const Tag830_0081E0E0 &); };
struct IStr830_0081E0E0 { void *vp; };
struct RZStr830_0081E0E0 : IStr830_0081E0E0, SStr830_0081E0E0 { unsigned ref; };
extern char DAT_00a80810_0081E0E0[];
struct O830_0081E0E0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void s4(); };
struct Msg830_0081E0E0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void s5(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void s12(void *); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void s16(int);
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54();
        virtual void s22(RZStr830_0081E0E0 *);
};
struct Cb830_0081E0E0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void s3(Msg830_0081E0E0 *); };
struct Entry830_0081E0E0 { O830_0081E0E0 *f0; int f4; RZStr830_0081E0E0 name; int a; Cb830_0081E0E0 *cb; int c, d; };
struct Node830_0081E0E0 { Node830_0081E0E0 *next, *prev; Entry830_0081E0E0 e; };
struct Thr830_0081E0E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void s13(int); };
struct CS830_0081E0E0 { int FUN_00930b35(); unsigned char FUN_00930b6d(); };
extern CS830_0081E0E0 DAT_00b4fe14_0081E0E0;
extern Node830_0081E0E0 *DAT_00b4fe2c_0081E0E0;
extern Thr830_0081E0E0 *DAT_00b4fda0_0081E0E0[3];
extern char DAT_00b4fdac_0081E0E0[3];
extern char DAT_00b4fdb0_0081E0E0[3];
char FUN_009205c9_0081E0E0();
void RZSTLFree(void *block);
int FUN_0081da00_0081E0E0(int);
void *FUN_009133da_0081E0E0(unsigned);
struct MsgRaw830_0081E0E0 { Msg830_0081E0E0 *FUN_009134d6(); };
struct hostent830_0081E0E0 { char *n; char **al; short t, l; char **addr; };
hostent830_0081E0E0 *__stdcall FUN_00823ef4_0081E0E0(const char *);
char FUN_0081e020_0081E0E0(RZStr830_0081E0E0 *, int, int);
__forceinline const unsigned &min830_0081E0E0(const unsigned &a, const unsigned &b) { return b < a ? b : a; }
#pragma code_seg(".text$0081E0E0")
unsigned __stdcall WorkerThreadFunction_0081E0E0(int *arg)
{
    unsigned idx = *arg;
    int *ps_a;
    operator delete(arg);
    for (;;)
    {
        if (DAT_00b4fdb0_0081E0E0[idx])
        {
            DAT_00b4fe14_0081E0E0.FUN_00930b35();
            if (DAT_00b4fda0_0081E0E0[idx] != 0)
                DAT_00b4fda0_0081E0E0[idx]->s13(1);
            break;
        }
        {
            DAT_00b4fe14_0081E0E0.FUN_00930b35();
            if (DAT_00b4fe2c_0081E0E0->next == DAT_00b4fe2c_0081E0E0)
            {
                unsigned cnt = 0;
                unsigned j = 0;
                if (j < 3)
                {
                    do
                    {
                        if (DAT_00b4fda0_0081E0E0[j])
                        {
                            cnt++;
                        }
                        j++;
                    }
                    while (j < 3);
                }
                if (cnt > 1)
                {
                    if (DAT_00b4fda0_0081E0E0[idx])
                        DAT_00b4fda0_0081E0E0[idx]->s13(1);
                    break;
                }
                DAT_00b4fdac_0081E0E0[idx] = 1;
                DAT_00b4fe14_0081E0E0.FUN_00930b6d();
                FUN_009205c9_0081E0E0();
                DAT_00b4fdac_0081E0E0[idx] = 0;
            }
            else
            {
                Entry830_0081E0E0 *src = &DAT_00b4fe2c_0081E0E0->next->e;
                Entry830_0081E0E0 e;
                e.f0 = src->f0;
                e.f4 = src->f4;
                RZStr830_0081E0E0 *np;
                np = &src->name;
                SStr830_0081E0E0 *s = np;
                e.name.b = 0;
                e.name.e = 0;
                e.name.c = 0;
                unsigned len = s->e - s->b;
                unsigned npos = (unsigned)-1;
                e.name.FUN_00408420(s->b, (s->b + min830_0081E0E0(npos, len)), *(const Tag830_0081E0E0 *)&arg);
                e.name.ref = 0;
                e.name.vp = DAT_00a80810_0081E0E0;
                ps_a = &e.a;
                *ps_a = src->a;
                e.cb = *(Cb830_0081E0E0 * *)&src->cb;
                e.c = src->c;
                e.d = src->d;
                {
                    Node830_0081E0E0 *n = DAT_00b4fe2c_0081E0E0->next;
                    Node830_0081E0E0 *nx = n->next;
                    Node830_0081E0E0 *pv;
                    pv = n->prev;
                    pv->next = nx;
                    nx->prev = pv;
                    void * *ps_vp = &n->e.name.vp;
                    *ps_vp = DAT_00a80810_0081E0E0;
                    if (n->e.name.b)
                    {
                        RZSTLFree(n->e.name.b);
                    }
                    RZSTLFree(n);
                }
                FUN_0081da00_0081E0E0(e.f4);
                DAT_00b4fe14_0081E0E0.FUN_00930b6d();
                if (e.cb)
                {
                    void *p = FUN_009133da_0081E0E0(0x2c);
                    Msg830_0081E0E0 *m = p ? ((MsgRaw830_0081E0E0 *)p)->FUN_009134d6() : 0;
                    if (m)
                    {
                        m->AddRef();
                    }
                    m->s5(0x43544312);
                    m->s12(arg);
                    hostent830_0081E0E0 *h = FUN_00823ef4_0081E0E0(e.name.b);
                    if (h)
                    {
                        long ip = *(int *)h->addr[0];
                        m->s16(ip);
                        m->s22(&e.name);
                        FUN_0081e020_0081E0E0(&e.name, ip, 0);
                    }
                    else
                    {
                        RZStr830_0081E0E0 c_250 = e.name;
                        m->s16(0);
                        m->s22(&e.name);
                    }
                    e.cb->s3(m);
                    e.f0->s4();
                    e.cb->Release();
                    m->Release();
                }
                e.name.vp = DAT_00a80810_0081E0E0;
                if (e.name.b)
                {
                    RZSTLFree(e.name.b);
                }
            }
        }
    }
    DAT_00b4fda0_0081E0E0[idx] = 0;
    DAT_00b4fe14_0081E0E0.FUN_00930b6d();
    return 0;
}
#pragma code_seg()
