#include <hash_map>
struct I4F_004F8DD0 { virtual bool QI(unsigned iid, void** out); virtual void vfn_0x04(); virtual void Release(); };
struct P4F_004F8DD0 { virtual bool QI(unsigned iid, void** out); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c();
    virtual void Reset(); };
struct Q4F_004F8DD0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void Set(int k, int v); virtual int Get(int k, int d); };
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
