#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct D4Msg { unsigned t, a, b; };
struct D4Q { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Has(int); };
struct D4Ch {
    void* vt; int x4; D4Q* q;
    bool BaseDoMessage(D4Msg* m);
    void PostInit(); void DoDelete(); void DoEdit(bool); void Sort(int, int); void DoClose();
    bool DoMessage(D4Msg* m);
};
#pragma code_seg(".text$00489490")
bool D4Ch::DoMessage(D4Msg* m)
{
    if (m->t != 3) {
        if (m->t != 0x920b687)
            return BaseDoMessage(m);
        PostInit();
        return true;
    }
    if (m->a != 0x287259f6) return true;
    {
        switch (m->b) {
        case 0x91c91bd:
            DoDelete();
            return true;
        case 0x91c91bc:
            DoEdit(false);
            return true;
        case 0x91c91bb:
            DoEdit(true);
            return true;
        case 0x942d1cb: {
            int r = 0;
            if (q->Has(0x11) || q->Has(0x10)) r = 1;
            Sort(0, r);
            return true;
        }
        case 0x42b7c353:
            DoClose();
            return true;
        case 0x942d1cc: {
            int r = 0;
            if (q->Has(0x11) || q->Has(0x10)) r = 1;
            Sort(1, r);
            break;
        }
        }
    }
    return true;
}
#pragma code_seg()







