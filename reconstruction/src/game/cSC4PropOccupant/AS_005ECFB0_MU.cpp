//@@block 005ECFB0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define VS1 virtual void VP(vslot,__COUNTER__)();
#define VS4 VS1 VS1 VS1 VS1
#define VS16 VS4 VS4 VS4 VS4
struct IU2_005ECFB0 { VS1 VS1 virtual void Release(); };
struct Inst_005ECFB0 { VS4 VS4 VS4 VS1 VS1 VS1 virtual void Set(float); int* vbp; };
struct Obj_005ECFB0 { virtual bool QI(unsigned, void*); };
struct Model_005ECFB0 { VS1 virtual void AddRef(); virtual void Release(); virtual unsigned Count(); virtual void Get(Obj_005ECFB0**, unsigned*); };
struct Msg_005ECFB0 { VS4 virtual unsigned Type(); VS4 VS4 VS4 VS1 VS1 virtual int Data(); };
struct Sub4_005ECFB0 { VS16 VS1 VS1 VS1 virtual Model_005ECFB0* GetModel(); };
struct Clock_005ECFB0 { VS16 VS16 virtual float Rate(); };
extern Clock_005ECFB0* DAT_00b43d5c_005ECFB0;
struct Alloc8_005ECFB0 { int idx; void* heap; Obj_005ECFB0* buf[8]; Obj_005ECFB0** FUN_005eccc0(unsigned); };
void __cdecl FUN_005e5620_005ECFB0(void*);
struct Prop_005ECFB0 { void* vt; Sub4_005ECFB0 sub; bool DoMessage(Msg_005ECFB0*); };
#pragma code_seg(".text$005ECFB0")
bool Prop_005ECFB0::DoMessage(Msg_005ECFB0* msg)
{
    if (msg->Type() != 0x86ad10ee)
    {
        return true;
    }
    Sub4_005ECFB0* s4 = &sub;
    Model_005ECFB0* m = s4->GetModel();
    if (m)
    {
        m->AddRef();
        unsigned n = m->Count();
        if (n)
        {
            int d = msg->Data();
            Alloc8_005ECFB0 al;
            float nc1 = DAT_00b43d5c_005ECFB0->Rate();
            float f = nc1 * *(float*)&d;
            al.idx = -1;
            al.heap = 0;
            Obj_005ECFB0** arr = al.FUN_005eccc0(n);
            m->Get(arr, &n);
            for (unsigned i = 0; i < n; i++)
            {
                Inst_005ECFB0* in;
                if (arr[i]->QI(0xa818edd8, &in))
                {
                    in->Set(f);
                    char* p = (char*)in + 4;
                    ((IU2_005ECFB0*)(p + (*(int**)p)[1]))->Release();
                }
            }
            if (al.idx != -1 && al.heap)
            {
                FUN_005e5620_005ECFB0(al.heap);
            }
        }
        m->Release();
    }
    return true;
}
#pragma code_seg()
