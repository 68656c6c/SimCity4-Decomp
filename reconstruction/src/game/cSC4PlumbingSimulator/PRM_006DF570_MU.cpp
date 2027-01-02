#include "SC4MessageIDs.h"
struct IKind_006DF570 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Is(unsigned id); };
struct IOcc_006DF570 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual IKind_006DF570* Kind(); };
struct IUnk_006DF570 { virtual char QI(unsigned id, void* out); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual unsigned GetId(); };
struct IMsg_006DF570 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int X(); virtual IOcc_006DF570* Occ();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int Z();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual int Data();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual IUnk_006DF570* Obj(); };
struct Sim_006DF570 { void DoMonthlySimulation(); char DoIdle(int n); void DoOccupantInserted(IOcc_006DF570* o); void DoOccupantRemoved(IOcc_006DF570* o); void ReadSimulatorTunableValues(); };
struct PlumbMsg_006DF570 {
  char _p0[0x10];
  unsigned char m10;
  char _p11[0x73];
  unsigned char* m84;
  int m88;
  char _p8c[0x30];
  int mbc;
  unsigned char mc0;
  char DoMessage(IMsg_006DF570* msg);
  __forceinline unsigned char& Cell_006DF570(int x, int z) { return (m84 + m88 * z)[x]; }
};
#pragma code_seg(".text$006DF570")
char PlumbMsg_006DF570::DoMessage(IMsg_006DF570* msg)
{
    switch (msg->Type())
    {
        case kSC4MessageSimNewMonth:
        ((Sim_006DF570*)((char*)this - 4))->DoMonthlySimulation();
        return 1;
        case kSC4MessageSimNewDay:
        return ((Sim_006DF570*)((char*)this - 4))->DoIdle(5);
        case kSC4MessageSimIdle:
        return ((Sim_006DF570*)((char*)this - 4))->DoIdle(msg->Data());
        case kSC4MessageConnectionsReady:
        m10 = 1;
        return 1;
        case kSC4MessageInsertOccupant:
        {
            IOcc_006DF570* o = msg->Occ();
            if (o->Kind()->Is(0x29244db))
            {
                break;
            }
            ((Sim_006DF570*)((char*)this - 4))->DoOccupantInserted(o);
            return 1;
        }
        case kSC4MessageTypeIngredChangesMade:
        ((Sim_006DF570*)((char*)this - 4))->ReadSimulatorTunableValues();
        break;
        case kSC4MessageRemoveOccupant:
        {
            IOcc_006DF570* o = msg->Occ();
            if (o->Kind()->Is(0x29244db))
            {
                break;
            }
            ((Sim_006DF570*)((char*)this - 4))->DoOccupantRemoved(o);
            break;
        }
        case 0xea1f0dcd:
        {
            int x = msg->X();
            int z = msg->Z();
            Cell_006DF570(x, z) &= 0xe0;
            mc0 = 1;
        }
        case 0xea418d8f:
        if (msg->X() == 0)
        {
            IUnk_006DF570* p = 0;
            IUnk_006DF570* o = msg->Obj();
            if (o)
            {
                if (p)
                {
                    IUnk_006DF570* t = p;
                    p = 0;
                    t->Release();
                }
                if (o->QI(0x773fef1, &p))
                {
                    if (p->GetId() == 0x4773ffe3 || p->GetId() == 0x4773ffe2)
                    {
                        mbc = 9;
                        mc0 = 1;
                    }
                }
            }
            if (p)
            {
                p->Release();
            }
        }
        break;
    }
    return 1;
}
#pragma code_seg()
