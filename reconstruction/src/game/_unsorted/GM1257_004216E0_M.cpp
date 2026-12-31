typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)
extern unsigned char DAT_00b20d58;

/* mac: cSC4AdvisorUIImageWinProc::DoWinProcMessage (mac 0021eec0, fp) */

struct G1257_Rel_004216E0 { virtual void s0(); virtual void s1(); virtual void Release(); };
struct G1257_Sa_004216E0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int Create(uint clsid, uint iid, void *out); };
struct G1257_Sb_004216E0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void *Alloc(int n); virtual void Free(void *p); };
struct G1257_Hold_004216E0 { G1257_Sb_004216E0 *p; void F00411870(); };
G1257_Sa_004216E0 *__cdecl G1257_GetSrv_004216E0();
#define G1257_DAT_004216E0 (*(G1257_Sb_004216E0 **)&DAT_00b20d58)
struct G1257_Node_004216E0 { G1257_Node_004216E0 *next, *prev; G1257_Rel_004216E0 *val; };
struct G1257_It_004216E0 { G1257_Node_004216E0 *p; };
struct G1257_L_004216E0 {
    G1257_It_004216E0 Erase(G1257_Node_004216E0 *n);
};
#pragma code_seg(".text$004216E0")
G1257_It_004216E0 G1257_L_004216E0::Erase(G1257_Node_004216E0 *n)
{
    G1257_Node_004216E0 *p = n->prev;
    G1257_Node_004216E0 *nx = n->next;
    p->next = nx;
    nx->prev = p;
    G1257_Rel_004216E0 *rv = n->val;
    if (rv) rv->Release();
    G1257_Sb_004216E0 *sb = G1257_DAT_004216E0;
    if (sb == 0) {
        G1257_Hold_004216E0 loc;
        loc.p = sb;
        G1257_Sa_004216E0 *s = G1257_GetSrv_004216E0();
        if (s != 0)
            s->Create(0x3ae4bea3, 0x3ae4beab, &loc);
        G1257_DAT_004216E0 = loc.p;
        loc.F00411870();
        sb = G1257_DAT_004216E0;
    }
    sb->Free(n);
    G1257_It_004216E0 r; r.p = nx; return r;
}
#pragma code_seg()


