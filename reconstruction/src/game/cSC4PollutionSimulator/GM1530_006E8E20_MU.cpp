//@@block 006E8E20
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
struct Msg10_006E8E20 { V4 virtual unsigned GetType();  V4 V1 virtual void* Get10(); V4 virtual int* Get15(); };
struct Sim10_006E8E20 { void Daily(); void Begin(); void Monthly(); void OccChanged(void* o, bool added); void Update(); void ReadTun(); };
struct Sub10_006E8E20 { char pad_u1[0x208]; bool flag; bool DoMessage(Msg10_006E8E20* m); };
#pragma code_seg(".text$006E8E20")
bool Sub10_006E8E20::DoMessage(Msg10_006E8E20* m)
{
    unsigned t = m->GetType();
    switch (t)
    {
    case 0x66956814:
        ((Sim10_006E8E20*)((char*)this - 4))->Daily();
        break;
    case 0x66956810:
        ((Sim10_006E8E20*)((char*)this - 4))->Begin();
        break;
    case 0x66956816:
        ((Sim10_006E8E20*)((char*)this - 4))->Monthly();
        break;
    case 0x99ef1142:
    case 0x99ef1143:
    {
        void* o = m->Get10();
        ((Sim10_006E8E20*)((char*)this - 4))->OccChanged(o, t == 0x99ef1142);
    }
        break;
    case 0xc6cdbf1a:
    {
        bool b = *m->Get15() == 1;
        if (flag == b)
            break;
        flag = b;
    }
    case 0x26d31ec1:
        ((Sim10_006E8E20*)((char*)this - 4))->Update();
        break;
    case 0xca1b151c:
        ((Sim10_006E8E20*)((char*)this - 4))->ReadTun();
        break;
    }
    return true;
}
#pragma code_seg()




