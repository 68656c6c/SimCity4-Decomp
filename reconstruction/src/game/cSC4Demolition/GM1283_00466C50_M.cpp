typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


struct G1283T_00466C50 { virtual void v0(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void f14(int); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void f30(int); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void f84(int); };
struct G1283M_00466C50 { G1283T_00466C50 *Ctor_009134D6(); };
void *__cdecl G1283_New_009133DA(unsigned n);
struct G1283G_00466C50 { virtual void g0(); virtual void g1(); virtual void g2(); virtual void send(G1283T_00466C50*); virtual void post(G1283T_00466C50*, int); };
extern G1283G_00466C50 *g1283_DAT_00b43ccc;
struct G1283D_00466C50 { void PostMessageA(int a, int b, bool post); };
#pragma code_seg(".text$00466C50")
void G1283D_00466C50::PostMessageA(int a, int b, bool post)
{
    G1283G_00466C50 *g = g1283_DAT_00b43ccc;
    void *m = G1283_New_009133DA(0x2c);
    G1283T_00466C50 *o = m ? ((G1283M_00466C50 *)m)->Ctor_009134D6() : 0;
    o->AddRef();
    o->f14(a);
    o->f30(b);
    o->f84(b);
    if (post)
        g->post(o, 0);
    else
        g->send(o);
    o->Release();
}
#pragma code_seg()


