#include "cS3DVector3.h"
typedef unsigned int uint;
struct IObj_0049E4D0 { virtual int QI_0049E4D0(int, int); virtual int AddRef(); virtual int Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void GetBounds(cS3DVector3*, cS3DVector3*); };
struct IFilter_0049E4D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Accept(IObj_0049E4D0*); };
struct ILock_0049E4D0 { virtual void vfn_0x00(); virtual void Lock(); virtual void Unlock(); };
struct Guard_0049E4D0 { int _pad0;
    ILock_0049E4D0* p;
    __forceinline Guard_0049E4D0(ILock_0049E4D0* l) : p(l) { p->Lock(); }
    __forceinline ~Guard_0049E4D0() { p->Unlock(); } };
struct Node_0049E4D0 { Node_0049E4D0* next; Node_0049E4D0* prev; uint data; };
struct Cell_0049E4D0 { Node_0049E4D0* head; };
struct Row_0049E4D0 { Cell_0049E4D0** cells; int a, b; };
struct Grid_0049E4D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Locate_0049E4D0(float, float, int*, int*);
    int p04, p08; bool m0c; char pad_0xd[7]; ILock_0049E4D0 m14; char pad_0x18[0x38 - 0x18]; Row_0049E4D0* m38;
    bool GetFirstOccupantByPosition(IObj_0049E4D0** out, float x, float y, IFilter_0049E4D0* filter);
};
#pragma code_seg(".text$0049E4D0")
bool Grid_0049E4D0::GetFirstOccupantByPosition(IObj_0049E4D0** out, float x, float y, IFilter_0049E4D0* filter)
{
    bool found = false;
    Guard_0049E4D0 g(&m14);
    if (m0c)
    {
        int row, col;
        Locate_0049E4D0(x, y, &row, &col);
        Cell_0049E4D0* c = m38[row].cells[col];
        if (c)
        {
            Node_0049E4D0* head = c->head;
            for (Node_0049E4D0* n = head->next; n != head; n = n->next)
            {
                IObj_0049E4D0* o = (IObj_0049E4D0*)(n->data & ~1u);
                if (filter && !filter->Accept(o))
                {
                    continue;
                }
                cS3DVector3 lo, hi;
                o->GetBounds(&lo, &hi);
                if (x >= lo.x && x < hi.x && y >= lo.z && y < hi.z)
                {
                    *out = o;
                    o->AddRef();
                    found = true;
                    break;
                }
            }
        }
    }
    return found;
}
#pragma code_seg()


