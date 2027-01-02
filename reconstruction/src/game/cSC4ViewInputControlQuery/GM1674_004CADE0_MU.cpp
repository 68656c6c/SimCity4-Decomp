#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Sa_004CADE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int Create(unsigned c, unsigned i, void *out); };
struct Sb_004CADE0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void *Alloc(int n); };
struct Hold_004CADE0 { Sb_004CADE0 *p; void F_00411870_004CADE0(); };
Sa_004CADE0 *__fastcall GetSrv_8793EC_004CADE0();
extern Sb_004CADE0 *DAT_00b207e4_004CADE0;
#define GETA_004CADE0(G) if (!G) { Hold_004CADE0 hd; hd.p = 0; Sa_004CADE0 *s = GetSrv_8793EC_004CADE0(); if (s) s->Create(0x3ae4bea3, 0x3ae4beab, &hd.p); G = hd.p; hd.F_00411870_004CADE0(); }
struct D { V64 V16 V16 V4 V4 V1 virtual int *Val(); };
struct C {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual D *Get(); };
struct H {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual C *Find(unsigned id); };
struct E {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual H *Holder(); };
struct Nd_004CADE0 { Nd_004CADE0 *next; Nd_004CADE0 *prev; E *val; };
struct L { Nd_004CADE0 *h; void Dtor(); };
struct Rect_004CADE0 { int x0, y0, x1, y1; };
struct Pt_004CADE0 { int x, y; };
struct Ob_004CADE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void GetRect(Rect_004CADE0 *r); };
struct M8_004CADE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Ob_004CADE0 *Get(int a, int b, int c); };
struct Mc_004CADE0 { V16 V16 V4 V4 V1 virtual void Find(L *l, Pt_004CADE0 *a, Pt_004CADE0 *b, int c, int d); V4 V1 V1 virtual void Free(L *l); };
extern M8_004CADE0 *DAT_00b43d08_004CADE0;
extern Mc_004CADE0 *DAT_00b43d0c_004CADE0;
char __cdecl SetStatic_4C6BF0_004CADE0(int a, int b, int v);
#pragma code_seg(".text$004CADE0")
char __cdecl SetOrGetAirportNoisePollution(int a1, int a2, char a3, int a4, int a5)
{
    int old;
    if (a3)
    {
        Ob_004CADE0 *o = DAT_00b43d08_004CADE0->Get(a4, a5, 0);
        if (!o)
        {
            return SetStatic_4C6BF0_004CADE0(a1, a2, 0);
        }
        Rect_004CADE0 rc;
        o->GetRect(&rc);
        L l;
        l.h = 0;
        GETA_004CADE0(DAT_00b207e4_004CADE0)
		Nd_004CADE0 *n = (Nd_004CADE0 *)DAT_00b207e4_004CADE0->Alloc(0xc);
        n->next = n;
        n->prev = n;
        l.h = n;
        Pt_004CADE0 p1, p2;
        p1.x = rc.x0;
        p1.y = rc.y0;
        p2.x = rc.x1;
        p2.y = rc.y1;
        DAT_00b43d0c_004CADE0->Find(&l, &p1, &p2, 0, -1);
        Nd_004CADE0 *head = l.h;
        Nd_004CADE0 *e = head->next;
        int sum = 0;
        if (e != head)
        {
            do
            {
                C *c = e->val->Holder()->Find(0x27812851);
                if (c)
                {
                    int v = *c->Get()->Val();
                    int s = v + sum;
                    if (v >= 0)
                    {
                        if (s >= sum)
                        {
                            sum = s;
                        }
                        else
                        {
                            sum = 0x7fffffff;
                        }
                    }
                    else
                    {
                        if (s <= sum)
                        {
                            sum = s;
                        }
                        else
                        {
                            sum = (int)0x80000000;
                        }
                    }
                }
                e = e->next;
            }
            while (e != head);
        }
        DAT_00b43d0c_004CADE0->Free(&l);
        if (sum < 0)
        {
            sum = 0;
        }
        char r = SetStatic_4C6BF0_004CADE0(a1, a2, sum);
        l.Dtor();
        return r;
    }
    return 1;
}
#pragma code_seg()




