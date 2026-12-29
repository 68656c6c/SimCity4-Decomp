#include <hash_map>
//@@block 004F8DD0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct I4F_004F8DD0 { virtual bool QI(unsigned iid, void** out); V1 virtual void Release(); };
struct P4F_004F8DD0 { virtual bool QI(unsigned iid, void** out); V1 virtual void Release(); V4 V4 V1 virtual void Reset(); };
struct Q4F_004F8DD0 { V1 V1 virtual void Release(); virtual void Set(int k, int v); virtual int Get(int k, int d); };
struct S4F_004F8DD0 { int rc; int f4; int f8; I4F_004F8DD0* src; void Unref(); };
struct SM4F_004F8DD0 { char p[0x34]; std::hash_map<unsigned, S4F_004F8DD0*> m; bool ResetSound(unsigned key); };
#pragma code_seg(".text$004F8DD0")
bool SM4F_004F8DD0::ResetSound(unsigned key)
{
    std::hash_map<unsigned, S4F_004F8DD0*>::iterator it = m.find(key);
    if (it == m.end())
        return false;
    S4F_004F8DD0 *s = (*it).second;
    if (s)
        s->rc++;
    P4F_004F8DD0 *p = 0;
    I4F_004F8DD0 *src = s->src;
    if (src->QI(0xbb1be367, (void**)&p))
    {
        p->Reset();
        Q4F_004F8DD0 *q = 0;
        if (p->QI(0xfd584467, (void**)&q))
        {
            Q4F_004F8DD0 *t = q;
            t->Set(0x15, t->Get(0x15, 0));
        }
        if (q)
            q->Release();
    }
    if (p)
        p->Release();
    s->Unref();
    return true;
}
// submitted: wave26-a; model claude-opus-5-5
