#include <string>
struct __declspec(novtable) ZIS_004C70C0_004C70C0 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class ZRS_004C70C0_004C70C0 : public ZIS_004C70C0_004C70C0, public std::string {
public:
    ZRS_004C70C0_004C70C0() : std::string(""), refCount(0) {}
    ZRS_004C70C0_004C70C0(const char *src);
    virtual ~ZRS_004C70C0_004C70C0() {}
    unsigned refCount;
};
struct G1017g_I_004C70C0 {
    virtual bool QI(unsigned long id, void* out); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void Set(ZRS_004C70C0_004C70C0* v); virtual void Get(ZRS_004C70C0_004C70C0* v);
};
bool __cdecl G1017g_SetEdit_004C70C0(int, int, ZRS_004C70C0_004C70C0*);
bool __cdecl G1017g_GetEdit_004C70C0(int, int, ZRS_004C70C0_004C70C0*, bool*);
bool __cdecl operator!=(const ZRS_004C70C0_004C70C0&, const ZRS_004C70C0_004C70C0&);
#pragma code_seg(".text$004C70C0")
bool __cdecl G1017g_Sync_004C70C0(int a1, int a2, bool toCtl, G1017g_I_004C70C0* obj)
{
    ZRS_004C70C0_004C70C0 v;
    bool r;
    {
        G1017g_I_004C70C0* p;
        if (obj && obj->QI(0x87dda3a9, &p))
        {
            p->Get(&v);
            p->Release();
        }
        if (toCtl)
        {
            r = G1017g_SetEdit_004C70C0(a1, a2, &v);
            return r;
        }
        else
        {
            ZRS_004C70C0_004C70C0 cur("");
            {
                bool ch;
                r = G1017g_GetEdit_004C70C0(a1, a2, &cur, &ch);
            }
            if (r && v != cur && obj->QI(0x87dda3a9, &p))
            {
                p->Set(&cur);
                p->Release();
            }
        }
    }
    return r;
}
