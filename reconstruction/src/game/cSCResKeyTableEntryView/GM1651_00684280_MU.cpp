//@@block 00684280
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define AT(T,o) (*(T*)((char*)this+(o)))
void* __cdecl FUN_005e55e0_00684280(unsigned);
struct Var_00684280 { int a; int* d; int rest[2]; Var_00684280* FUN_009166d4(); void FUN_00915014(int, int); void FUN_00915eb5(); char _dbs_prm[4]; };
struct Base4_00684280 { void FUN_00686450(); };
struct Dlg_00684280 { V1 virtual void AddRef(); V4 virtual void SetV(Var_00684280*); virtual void Exec(Var_00684280*); };
struct Vw_00684280 { V1 V1 V1 virtual void A(int); virtual void B(int); };
struct Win { V4 V1 virtual void Done(); V16 V16 V16 V1 virtual void Pos(int, int, int, int); virtual void Move(int, int); };
struct Win2_00684280 { V16 V16 V4 V4 V1 virtual int W(); virtual int H(); };
struct Hold_00684280 { V1 V1 V1 virtual Win2_00684280* Top(); V16 V16 V4 V1 virtual int Add(Win*); };
struct Child_00684280 { V64 V4 virtual void Set(int, int); };
struct Par_00684280 { V4 V1 V1 virtual Hold_00684280* GetH(); V16 V4 V4 V1 V1 V1 virtual Child_00684280* Find(unsigned); };
struct Sink_00684280 { V4 V4 V1 virtual void Put(int*); };
struct T { V4 V4 V4 V1 virtual void Close(int); void Run(); };
#pragma code_seg(".text$00684280")
void T::Run()
{
    T* self = this;
    Var_00684280 out_s1;
    out_s1.FUN_009166d4();
    int* o = (int*)FUN_005e55e0_00684280(0x12c);
    if (o != 0)
    {
        *o = 0xaace34;
        ((Base4_00684280*)(o + 1))->FUN_00686450();
        *o = 0xaad0d8;
        *(o + 1) = 0xaad0b4;
        o[2] = 0xaace58;
        ((Var_00684280*)(o + 0x46))->FUN_009166d4();
    }
    else
    {
        o = 0;
    }
    ((Dlg_00684280*)o)->AddRef();
    char ok;
    {
    Var_00684280 v_s1;
    v_s1.FUN_009166d4();
    v_s1.FUN_00915014(0, 3);
    v_s1.d[0] = AT(int, 0xfc);
    v_s1.d[1] = AT(int, 0xf8);
    v_s1.d[2] = AT(int, 0x100);
    ((Dlg_00684280*)o)->SetV(&v_s1);
    Vw_00684280* vw = (Vw_00684280*)(o + 1);
    vw->B(1);
    vw->A(1);
    Win* win = (Win*)(o + 2);
    win->Pos(0, 0, 0x23f, 0x1db);
    {
        win->Move(((((Par_00684280*)((char*)this + 8))->GetH()->Top())->W() - 0x23f) / 2, ((((Par_00684280*)((char*)this + 8))->GetH()->Top())->H() - 0x1db) / 2);
        int added = ((Par_00684280*)((char*)this + 8))->GetH()->Add(win);
        ok = added == 0;
        {
            ((Dlg_00684280*)o)->Exec(&out_s1);
            win->Done();
            v_s1.FUN_00915eb5();
        }
    }
    }
        {
            if (!ok)
            {
                int tmp[3];
                tmp[0] = 0;
                tmp[1] = 0;
                tmp[2] = 0;
                int* d = out_s1.d;
                tmp[1] = d[0];
                tmp[0] = d[1];
                tmp[2] = d[2];
                AT(Sink_00684280*, 0x104)->Put(tmp);
                Child_00684280* c = ((Par_00684280*)((char*)this + 8))->Find(0xda0adbaa);
                AT(char, 0x11d) = 1;
                if (c != 0)
                {
                    c->Set(2, 1);
                }
                self->Close(1);
            }
            out_s1.FUN_00915eb5();
        }
}
#pragma code_seg()


