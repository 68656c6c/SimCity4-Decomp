struct MsgPt_004E0A70 { int pad; int x; int y; };
struct Msg_004E0A70 { unsigned type; unsigned d4; int d8; MsgPt_004E0A70* dc; };
struct IShow_004E0A70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Show(bool b); };
struct IMsg2_004E0A70 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned t);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetData1(unsigned d); };
struct cRZMessage2Standard_004E0A70 : IMsg2_004E0A70 { cRZMessage2Standard_004E0A70* Ctor(); };
void* __cdecl Msg2New_9133da_004E0A70(unsigned n);
struct IMsgServ_004E0A70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Post(IMsg2_004E0A70* m); };
extern IMsgServ_004E0A70* g_msgServ_b43ccc_004E0A70;
struct ICityPick_004E0A70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool Pick(int x, int y, bool f, void** out); };
struct IView_004E0A70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void f50(void* o, int a, int b); };
extern IView_004E0A70* g_view_b43cb0_004E0A70;
bool __cdecl DoModelessWin_78c590_004E0A70();
struct cGZWin { char DoMessage(Msg_004E0A70* m); };
struct cWinSC4App_004E0A70 : cGZWin {
    char unknown_0x00[0xdc]; IShow_004E0A70* mdc; char unknown_0xe0[0x18]; ICityPick_004E0A70* mf8;
    char DoMessage(Msg_004E0A70* m);
};
#pragma code_seg(".text$004E0A70")
char cWinSC4App_004E0A70::DoMessage(Msg_004E0A70* m)
{
    switch (m->type)
    {
        case 0x4348b111:
        {
            if (mdc)
                mdc->Show(m->d4 != 0);
            IMsgServ_004E0A70* s = g_msgServ_b43ccc_004E0A70;
            if (s)
            {
                void* mem = Msg2New_9133da_004E0A70(0x2c);
                cRZMessage2Standard_004E0A70* msg = mem ? ((cRZMessage2Standard_004E0A70*)mem)->Ctor() : 0;
                if (msg)
                {
                    msg->AddRef();
                }
                msg->SetType(0x4348b111);
                msg->SetData1(m->d4);
                s->Post(msg);
                msg->Release();
            }
            break;
        }
        case 0x230e27ac:
        if (m->d4 == 0xea5edb88)
        {
            DoModelessWin_78c590_004E0A70();
            return true;
        }
        break;
        case 0x1b:
        {
            long k;
            k = m->d8;
            if (5 == k || k == 6)
            {
                MsgPt_004E0A70* p = m->dc;
                int a_458 = p->x;
                int a_457 = p->y;
                void* out = 0;
                if (mf8->Pick(a_458, a_457, k == 5, &out))
                {
                    g_view_b43cb0_004E0A70->f50(out, 0, 0);
                    return true;
                }
                return false;
            }
            break;
        }
    }
    return cGZWin::DoMessage(m);
}
#pragma code_seg()
