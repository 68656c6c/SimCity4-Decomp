#include "cIGZWin.h"
#include "cRZString.h"
#include <map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V2 V1 V1
#define V4 V2 V2
#define V8 V4 V4
#define V16 V8 V8
#define V32 V16 V16
#define V64 V32 V32
struct cIGZString;
struct cIListCtrl_0066F740 : cIGZUnknown {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual unsigned GetSelection(); };
struct cITextCtrl_0066F740 : cIGZUnknown { virtual void vfn_0x0c(); virtual void SetText(cRZString* s); };
struct cIViewImpl_0066F740 { V64 V4 V1 virtual void Activate(); virtual void Deactivate(); };
struct cIValueEditView_0066F740 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual cIViewImpl_0066F740* GetImpl(); };
template<class T> struct cRZAutoRefCount_0080E810_0066F740 { T* p; cRZAutoRefCount_0080E810_0066F740() : p(0) {} };
class cISCValueEditView_0080E810_0066F740;
void FUN_0066e430_0066F740(unsigned long key, cRZString* s);
struct TS_0066F740_0066F740 {
    V32 V2 virtual cIGZWin* GetChildWindowFromID(unsigned long id);
    char pad_0x4[0xdc - 4];
    unsigned long* keysBegin; unsigned long* keysEnd; unsigned long* keysCap;
    std::map<unsigned long, cRZAutoRefCount_0080E810_0066F740<cISCValueEditView_0080E810_0066F740> > views;
    cIValueEditView_0066F740* current;
    bool F66f530_0066F740(unsigned long p);
    bool GZOnCommand(unsigned long type, unsigned long id);
};
#pragma code_seg(".text$0066F740")
bool TS_0066F740_0066F740::GZOnCommand(unsigned long type, unsigned long id)
{
    bool r = false;
    switch (type)
    {
    case 0x287259f6:
        r = F66f530_0066F740(id);
        break;
    case 0xe8711255:
        if (id == 0xfa12b77f)
    {
        cIGZWin* w = GetChildWindowFromID(0xfa12b77f);
        if (!w)
            return true;
        if (w->QueryInterface(0x412ce496, (void**)&type))
        {
            unsigned sel = ((cIListCtrl_0066F740*)type)->GetSelection();
            if (sel < (unsigned)(keysEnd - keysBegin))
            {
                if (current)
                    current->GetImpl()->Deactivate();
                unsigned long key = keysBegin[sel];
                current = (cIValueEditView_0066F740*)views[key].p;
                if (current)
                    current->GetImpl()->Activate();
                if (GetChildWindowFromID(0x87c30d17)->QueryInterface(0x212cdc1f, (void**)&id))
                {
                    cRZString s;
                    FUN_0066e430_0066F740(key, &s);
                    ((cITextCtrl_0066F740*)id)->SetText(&s);
                    ((cITextCtrl_0066F740*)id)->Release();
                }
            }
            ((cIListCtrl_0066F740*)type)->Release();
        }
    }
        break;
    }
    return r;
}
#pragma code_seg()
