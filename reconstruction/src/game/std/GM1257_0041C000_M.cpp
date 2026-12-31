typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)
extern unsigned char DAT_00b207dc;

/* mac: cSC4AdvisorSystem::DoLink (mac 001e5390, string) */

struct G1257_Rel_0041C000 { virtual void s0(); virtual void s1(); virtual void Release(); };
struct G1257_Sa_0041C000 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int Create(uint clsid, uint iid, void *out); };
struct G1257_Sb_0041C000 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct G1257_Hold_0041C000 { G1257_Sb_0041C000 *p; void F00411870(); };
G1257_Sa_0041C000 *__cdecl G1257_GetSrv_0041C000();
#define G1257_DAT_0041C000 (*(G1257_Sb_0041C000 **)&DAT_00b207dc)
struct G1257_Node_0041C000 { G1257_Node_0041C000 *next, *prev; G1257_Rel_0041C000 *val; };
struct G1257_It_0041C000 { G1257_Node_0041C000 *p; };
struct G1257_L_0041C000 {
    G1257_It_0041C000 Erase(G1257_Node_0041C000 *n);
};
#pragma code_seg(".text$0041C000")
G1257_It_0041C000 G1257_L_0041C000::Erase(G1257_Node_0041C000 *n)
{
    G1257_Node_0041C000 *p = n->prev;
    G1257_Node_0041C000 *nx = n->next;
    p->next = nx;
    nx->prev = p;
    G1257_Rel_0041C000 *rv = n->val;
    if (rv) rv->Release();
    G1257_Sb_0041C000 *sb = G1257_DAT_0041C000;
    if (sb == 0) {
        G1257_Hold_0041C000 loc;
        loc.p = sb;
        G1257_Sa_0041C000 *s = G1257_GetSrv_0041C000();
        if (s != 0)
            s->Create(0x3ae4bea3, 0x3ae4beab, &loc);
        G1257_DAT_0041C000 = loc.p;
        loc.F00411870();
        sb = G1257_DAT_0041C000;
    }
    sb->Free(n);
    G1257_It_0041C000 r; r.p = nx; return r;
}
#pragma code_seg()


