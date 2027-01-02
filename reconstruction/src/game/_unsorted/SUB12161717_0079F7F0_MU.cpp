#include <vector>
#include <algorithm>
#include "gzcom.h"
struct Key79_0079F7F0 { unsigned long a; unsigned long b; unsigned long c; unsigned long d; };
struct Msg79_0079F7F0 : cIGZUnknown {
    virtual void pv3(); virtual void pv4(); virtual void pv5(); virtual void pv6();
    virtual unsigned long GetType();
    virtual void pv8(); virtual void pv9(); virtual void pv10();
    virtual void GetKey(Key79_0079F7F0*);
};
struct Typed79_0079F7F0 : cIGZUnknown {
    virtual void pv3(); virtual void pv4(); virtual void pv5(); virtual void pv6();
    virtual unsigned long GetType();
};
struct Filter79_0079F7F0 : cIGZUnknown {
    virtual bool Accept(Msg79_0079F7F0*);
};
struct Set79_0079F7F0 : cIGZUnknown {
    virtual void pv3(); virtual void pv4(); virtual void pv5(); virtual void pv6();
    virtual void pv7(); virtual void pv8(); virtual void pv9(); virtual void pv10();
    virtual void pv11(); virtual void pv12(); virtual void pv13(); virtual void pv14();
    virtual void pv15();
    virtual void pv16(); virtual void pv17(); virtual void pv18(); virtual void pv19();
    virtual void pv20(); virtual void pv21();
    virtual bool Contains(unsigned long);
};
struct Item79_0079F7F0 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5(); virtual void pv6(); virtual void pv7();
    virtual void pv8(); virtual void pv9(); virtual void pv10(); virtual void pv11();
    virtual void pv12(); virtual void pv13();
    virtual void pv14(); virtual void pv15(); virtual void pv16(); virtual void pv17();
    virtual void pv18(); virtual void pv19(); virtual void pv20(); virtual void pv21();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual int GetCount();
};
struct Mgr79_0079F7F0 {
    virtual void pv0(); virtual void pv1(); virtual void pv2(); virtual void pv3();
    virtual void pv4(); virtual void pv5();
    virtual Item79_0079F7F0* Find(unsigned long, unsigned long, int);
};
extern Mgr79_0079F7F0* g_pMgr79_0079F7F0;
struct MsgFilter79_0079F7F0 {
    void* vtbl;
    char pad4[8];
    std::vector<unsigned long> types;
    std::vector<unsigned long> ids;
    Filter79_0079F7F0* mpFilterA;
    Filter79_0079F7F0* mpFilterB;
    bool mbInvertTypes;
    bool mbInvertIds;
    bool mbDefault;
    bool IsOccupantIncluded(Msg79_0079F7F0* msg);
};
#pragma code_seg(".text$0079F7F0")

bool MsgFilter79_0079F7F0::IsOccupantIncluded(Msg79_0079F7F0* msg)
{
    unsigned long type = msg->GetType();
    if (type == 0x497f6d9d)
    {
        Key79_0079F7F0 key;
        msg->GetKey(&key);
        Item79_0079F7F0* item = g_pMgr79_0079F7F0->Find(key.a, key.b, 0);
        if (!item || item->GetCount() < 2)
            return mbDefault;
    }
    bool result = mbInvertTypes;
    std::vector<unsigned long>::iterator end = types.end();
    if (end != std::find(types.begin(), end, type))
        result = !result;
    if (result)
    {
        Set79_0079F7F0* set;
        if (type == 0xc772bf98 && msg->QueryInterface(0xa821ef94, (void**)&set))
        {
            result = mbInvertIds;
            for (std::vector<unsigned long>::iterator it = ids.begin(), e2 = ids.end(); it != e2; ++it)
            {
                if (set->Contains(*it))
                {
                    result = !result;
                    break;
                }
            }
            set->Release();
        }
    }
    if (!result)
    {
        Filter79_0079F7F0* f = mpFilterA;
        if (f && f->Accept(msg))
            return true;
        f = mpFilterB;
        if (f && f->Accept(msg))
            return true;
        if (mbDefault && type == 0xa823821e)
        {
            Typed79_0079F7F0* t = 0;
            if (msg->QueryInterface(0xe9793a65, (void**)&t))
            {
                unsigned long tt = t->GetType();
                if (tt == 0xab72fbb3 || tt == 0xcb79919b)
                {
                    if (t)
                        t->Release();
                    return true;
                }
            }
            if (t)
                t->Release();
        }
    }
    return result;
}



#pragma code_seg()
