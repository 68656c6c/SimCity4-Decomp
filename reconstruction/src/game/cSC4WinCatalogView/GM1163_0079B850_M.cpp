#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
void rz_free(void*);
extern char g_a80810[];
struct Std { char *b; char *e; char *c; void app(const char*); void app2(const Std*); };
struct RZ {
    const void *vt; Std s; int len;
    RZ(const char*);
    __forceinline ~RZ() { vt = g_a80810; if (s.b) rz_free(s.b); }
};
struct RZ2 { const void *vt; Std s; int len; RZ2(); ~RZ2(); };
void SC4MakeMoneyString(unsigned __int64, RZ2*);
struct Rc { int a, b, c, d; };
struct Pt { int x, y; };
struct Inner { V64 V4 V1 virtual void Show(); virtual void Hide(); };
struct Tip {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Inner *W(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void SetText(RZ*); virtual void vfn_0x1c(); virtual void SetImg(int);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void SetPos(Pt*); virtual void vfn_0x40(); virtual void SetB(Rc*); virtual void vfn_0x48(); virtual void SetC(Rc*);
    virtual int *GetRc();
};
struct Item { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual const char *Name(); virtual int Img(); virtual int Cost(); };
struct Base { V16 V16 V16 V4 V4 V1 V1 V1 V1 virtual void ToPt(Pt*,int*); V16 V4 V4 V4 V1 V1 V1 virtual void Inval(); };
struct CV { char pad_0x0[0xdc]; Item** f_0xdc; char pad_0xe0[0xc]; int f_0xec; int f_0xf0; char pad_0xf4[0x4]; int f_0xf8; int f_0xfc; int f_0x100; int f_0x104; Tip* f_0x108;  void SetHighlightedItem(int idx); };
#pragma code_seg(".text$0079B850")
void CV::SetHighlightedItem(int idx)
{
    if (idx != f_0xf0)
    {
        Base *bs = (Base*)((char*)this + 4);
        f_0xf0 = idx;
        bs->Inval();
        if (f_0x108 != 0)
        {
            if (f_0xf0 >= 0)
            {
                Item *it = f_0xdc[f_0xf0];
                int *q = f_0x108->GetRc();
                Rc rc;
                rc.a = q[0];
                int * c_6;
                c_6 = q;
                rc.b = c_6[1];
                rc.c = q[2];
                rc.d = q[3];
                RZ s(it->Name());
                if ((unsigned)it->Cost() > 0)
                {
                    if (f_0x104 != 0)
                    {
                        RZ2 m;
                        SC4MakeMoneyString((unsigned)it->Cost(), &m);
                        s.s.app(" - ");
                        s.s.app2(&m.s);
                    }
                }
                Pt pt;
                pt.x = f_0xf8 + 0x10;
                pt.y = (f_0xf0 - f_0xec) * (f_0x100 + f_0xfc) + f_0xfc / 2;
                bs->ToPt(&pt, &pt.y);
                rc.a = pt.x;
                f_0x108->SetText(&s);
                Tip *tp = f_0x108;
                tp->SetImg(it->Img());
                f_0x108->SetPos(&pt);
                {
                    Rc z;
                    z.a = 0;
                    z.b = 0;
                    z.c = 0;
                    z.d = 0;
                    f_0x108->SetB(&z);
                }
                f_0x108->SetC(&rc);
                f_0x108->W()->Show();
            }
            else
            {
                f_0x108->W()->Hide();
            }
        }
    }
}
#pragma code_seg()




