#ifndef VP_
#define VP_(a,b) a##b
#endif
extern "C" unsigned int __cdecl strlen(const char*);
#pragma intrinsic(strlen)
template <class T> struct Z_prmz_0047FF30 { T v; Z_prmz_0047FF30() : v(0) {} Z_prmz_0047FF30(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } Z_prmz_0047FF30 &operator=(T x) { v = x; return *this; } };
struct K11S_0047FF30 { char* b; char* e; char* cap; void Append(const char* b, const char* e, char* d); };
struct K11Rz_0047FF30 { void* vt; K11S_0047FF30 s; int m10; };
struct K11Key_0047FF30 { Z_prmz_0047FF30<int> i; Z_prmz_0047FF30<int> t; Z_prmz_0047FF30<int> g; };
struct K11Props_0047FF30 { virtual bool QI(unsigned iid, void** out); virtual void AddRef(); virtual void Release(); virtual bool Has(unsigned id); };
struct K11Res_0047FF30 { virtual bool QI(unsigned iid, void** out); virtual void AddRef(); virtual void Release(); };
struct K11RM_0047FF30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(K11Key_0047FF30* k, unsigned iid, K11Res_0047FF30** out, int a, int b); };
struct K11Src_0047FF30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool GetKey(int id, K11Key_0047FF30* k); };
extern K11RM_0047FF30* g_b43ca8_0047FF30;
bool K11_GetProp_0047FF30(K11Props_0047FF30* p, unsigned id, K11Rz_0047FF30* out);
__forceinline void K11_App_0047FF30(K11S_0047FF30* s, const char* p) { char d; s->Append(p, p + strlen(p), &d); }
#pragma code_seg(".text$0047FF30")
unsigned __stdcall GetFoundationNameAndImplementationType(int id, K11Rz_0047FF30* out, K11Src_0047FF30* src)
{
    int type = 0;
    bool paren = false;
    K11Key_0047FF30 key;
    {
        K11Res_0047FF30 *res;
        if (src->GetKey(id, &key) && g_b43ca8_0047FF30)
        {
            if (g_b43ca8_0047FF30->Get(&key, 0xa52160f5, &res, 0, 0))
            {
                {
                    K11Props_0047FF30* props;
                    if (res->QI(0x25216283, (void**)&props))
                    {
                        type = props->Has(0x68fcff37) ? 3 : 1;
                        K11_GetProp_0047FF30(props, 0x20, out);
                        paren = out->s.b != out->s.e;
                        props->Release();
                    }
                }
                res->Release();
                if (paren)
                {
                    K11_App_0047FF30(&out->s, " (");
                }
            }
        }
        switch (type)
        {
            case 1:
            K11_App_0047FF30(&out->s, "Custom");
            break;
            case 2:
            K11_App_0047FF30(&out->s, "Generic");
            break;
            default:
            K11_App_0047FF30((&out->s), "Unknown implementation type");
            break;
            case 3:
            K11_App_0047FF30(&out->s, "Algorithmic");
            break;
        }
        if (paren)
        {
            K11_App_0047FF30(&out->s, ")");
        }
    }
    key.i = 0;
    return type;
}
#pragma code_seg()







