//@@block 005290F0
#define D1_005290F0(a) virtual void a();
#define D4_005290F0(a) D1_005290F0(a##0) D1_005290F0(a##1) D1_005290F0(a##2) D1_005290F0(a##3)
void *__cdecl Alloc_0090CF54_005290F0(unsigned n);
void __cdecl Free_0090CF63_005290F0(void *p);
struct Vec_5290F0_005290F0 { char *b, *e, *c; void Assign_4089b0(Vec_5290F0_005290F0 *src, int pos, int n, void *al); };
struct Str_5290F0_005290F0 { void *vt; char *b, *e, *c; int z; };
struct Out_5290F0_005290F0 { void *vt; Vec_5290F0_005290F0 v; int z; };
#define SINIT_005290F0(s) s.b = 0; s.e = 0; s.c = 0; s.b = (char *)Alloc_0090CF54_005290F0(8); s.e = s.b; s.c = s.b + 8; *s.b = 0; s.vt = (void *)0xa80810; s.z = 0;
#define SFREE_005290F0(s) s.vt = (void *)0xa80810; if (s.b) Free_0090CF63_005290F0(s.b);
struct SV_5290F0_005290F0 { D4_005290F0(a) D4_005290F0(b) D4_005290F0(c) D1_005290F0(d0) virtual void V13(unsigned); };
struct Q_5290F0_005290F0 { D1_005290F0(a0) D1_005290F0(a1) virtual void Release(); D4_005290F0(b) D4_005290F0(c) D1_005290F0(d) virtual unsigned V12(); };
struct P_5290F0_005290F0 { virtual bool V0(unsigned, Q_5290F0_005290F0 **); };
struct T_5290F0_005290F0 { char pad_0xad[0xa50]; P_5290F0_005290F0 *p; Out_5290F0_005290F0 *F(Out_5290F0_005290F0 *out); };
#pragma code_seg(".text$005290F0")
Out_5290F0_005290F0 *T_5290F0_005290F0::F(Out_5290F0_005290F0 *out)
{
    Out_5290F0_005290F0 *o;
    Out_5290F0_005290F0 * c_98 = out;
    out = c_98;
    {
        Q_5290F0_005290F0 *q;
        Str_5290F0_005290F0 s;
        SINIT_005290F0(s);
        P_5290F0_005290F0 *& pm_p = p;
        if (pm_p != 0)
        {
            {
                q = 0;
                if (pm_p->V0(0x87dda3a9, &q))
                {
                    ((SV_5290F0_005290F0 *)&s)->V13(q->V12());
                }
                if (q != 0)
                {
                    q->Release();
                }
            }
        }
        {
            o->v.Assign_4089b0((Vec_5290F0_005290F0 *)&s.b, 0, -1, &out);
            o->vt = (void *)0xa80810;
            o->z = 0;
            SFREE_005290F0(s);
            return o;
            o = out;
        }
    }
}
#pragma code_seg()
