#include "SC4MessageIDs.h"
struct Msg10_006E8E20 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void* Get10();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual int* Get15(); };
struct Sim10_006E8E20 { void Daily(); void Begin(); void Monthly(); void OccChanged(void* o, bool added); void Update(); void ReadTun(); };
struct Sub10_006E8E20 { char pad_u1[0x208]; bool flag; bool DoMessage(Msg10_006E8E20* m); };
#pragma code_seg(".text$006E8E20")
bool Sub10_006E8E20::DoMessage(Msg10_006E8E20* m)
{
    unsigned t = m->GetType();
    switch (t)
    {
    case kSC4MessageSimNewDay:
        ((Sim10_006E8E20*)((char*)this - 4))->Daily();
        break;
    case 0x66956810:
        ((Sim10_006E8E20*)((char*)this - 4))->Begin();
        break;
    case kSC4MessageSimNewMonth:
        ((Sim10_006E8E20*)((char*)this - 4))->Monthly();
        break;
    case kSC4MessageInsertOccupant:
    case kSC4MessageRemoveOccupant:
    {
        void* o = m->Get10();
        ((Sim10_006E8E20*)((char*)this - 4))->OccChanged(o, t == kSC4MessageInsertOccupant);
    }
        break;
    case kSC4MessagePreViewLevelChange:
    {
        bool b = *m->Get15() == 1;
        if (flag == b)
            break;
        flag = b;
    }
    case kSC4MessagePostCityInit:
        ((Sim10_006E8E20*)((char*)this - 4))->Update();
        break;
    case kSC4MessageTypeIngredChangesMade:
        ((Sim10_006E8E20*)((char*)this - 4))->ReadTun();
        break;
    }
    return true;
}
#pragma code_seg()




