//@@block 0055B6D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Sub55_0055B6D0 { float *FUN_0046b4a0(); };
struct Prm55_0055B6D0 { int pad[2]; float f8; };
struct Obj55_0055B6D0 { char pad[0xc]; Sub55_0055B6D0 *s; char pad_0xad2[0x54]; Prm55_0055B6D0 *p; };
struct Msg55_0055B6D0 { int pad[1]; int type; char pad_0xad2[0x28]; int f30; float f34; };
struct Veh55_0055B6D0 { V64 V1 V1 V1 virtual Obj55_0055B6D0 *Get(); bool H(Msg55_0055B6D0 *); bool HandleEnterState(Msg55_0055B6D0 *); };
#pragma code_seg(".text$0055B6D0")
bool Veh55_0055B6D0::HandleEnterState(Msg55_0055B6D0 *m)
{
    if (m->type == 0x10)
    {
        m->f30 = 0;
        Obj55_0055B6D0 *o = Get();
        if (o != 0)
        {
            Prm55_0055B6D0 *p;
            if (o->p != 0)
            {
                p = o->p;
            }
            else
            {
                if (o->s == 0)
                {
                    goto fail;
                }
                else
                {
                    p = (Prm55_0055B6D0 *)o->s->FUN_0046b4a0();
                }
            }
            if (p != 0)
            {
                m->f34 = p->f8;
            }
            else
            {
                fail:
                m->f34 = 1.0f;
            }
        }
    }
    return H(m);
}
#pragma code_seg()
