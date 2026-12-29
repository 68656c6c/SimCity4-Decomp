//@@block 004DCA70
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Rect_4DC { int a, b, c, d; };
extern void* VT_a86364[];
struct Map_4DC { void* vt; int p[4]; void Dtor(); };
struct Reg_4DC { Rect_4DC r; Map_4DC m; void Ctor(const Rect_4DC* r, int f); };
struct IP_4DC { V1 V1 virtual void Release(); V4 V1 V1 virtual bool Test(unsigned f); };
struct ID_4DC { virtual bool QI(unsigned id, void** pp); V4 V4 V1 V1 virtual void GetRect(Rect_4DC* r); };
struct IM_4DC { V4 virtual unsigned Type(); V4 V1 virtual ID_4DC* Data(); V4 V4 virtual unsigned Kind(); };
struct O_4DC { V4 V4 V1 V1 V1 virtual void Update(Reg_4DC* r, int a, int b, int c, int d, int e, int f, int g, int h, int i); };
struct S_4DC { bool DoMessage(IM_4DC* msg); };
#pragma code_seg(".text$004DCA70")
bool S_4DC::DoMessage(IM_4DC* msg)
{
    if (msg->Type() != 0x99ef1142)
    {
        return true;
    }
    ID_4DC* d = msg->Data();
    bool go = false;
    IP_4DC* p;
    if (msg->Kind() == 0xc772bf98 && d->QI(0xa821ef94, (void**)&p))
    {
        if (!p->Test(0x80200090))
        {
            go = true;
        }
        p->Release();
        if (go)
        {
            Rect_4DC r;
            d->GetRect(&r);
            Reg_4DC reg;
            reg.Ctor(&r, 1);
            ((O_4DC*)((char*)this - 4))->Update(&reg, 0, 1, 1, 0, 1, 1, 0, 0, 0);
            reg.m.vt = VT_a86364;
            reg.m.Dtor();
        }
    }
    return true;
}
#pragma code_seg()




