#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V8 V4 V4
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G991_Pt { int m0; int x; int y; };
struct G991_Msg { unsigned type; int a; int b; G991_Pt* p; };
struct G991_Sub { V64 V16 V8 V4 virtual void Refresh(); char unknown_0x04[0x10c]; bool m110; };
struct G991_Pick {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Pick(int, int, bool, unsigned*); };
struct G991_Ui {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Post(unsigned, int, int); };
extern G991_Ui* g991_ui;
struct G991_Screen {
    char unknown_0x00[0xe0]; G991_Sub* e0; char unknown_0xe4[0x24]; G991_Pick* p108; char unknown_0x10c[0x6c]; float f178; float f17c;
    bool BaseDoMessage(G991_Msg*); bool DoMessage(G991_Msg*);
};
#pragma code_seg(".text$007AB9F0")
bool G991_Screen::DoMessage(G991_Msg* msg)
{
    switch (msg->type) {
    case 0x8a4bac53: {
        G991_Sub* s = e0;
        s->m110 = true;
        s->Refresh();
        return true;
    }
    case 0x1b: {
        int k = msg->b;
        if (k == 5 || k == 6) {
            G991_Pt* p = msg->p;
            int x = p->x;
            int y = p->y;
            unsigned id = 0;
            if (p108->Pick(x, y, k == 5, &id)) {
                g991_ui->Post(id, 0, 0);
                return true;
            }
            return false;
        }
        break;
    }
    case 0x8a4bac5b:
        e0->m110 = false;
        return true;
    case 0xaaa1cdf2: {
        int dx = msg->a;
        int dy = msg->b;
        f178 += (float)dx * 0.00390625f;
        f17c += (float)dy * 0.00390625f;
        return true;
    }
    }
    return BaseDoMessage(msg);
}
#pragma code_seg()



