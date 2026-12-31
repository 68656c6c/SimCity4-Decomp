__forceinline unsigned G158Len_00588DD0(const char *s) { const char *q = s + 1; while (*s++) {} return s - q; }
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)
struct G158Str_00588DD0 { void Assign(const char *b, const char *e); int x; unsigned y; };
char *__cdecl G158Tr_00586AC0(char *f, char *l, char *o, int (__cdecl *fn)(int));
int __cdecl G158Lower_009F0543(int c);
struct G158Ent_00588DD0 { char unknown_0x00[0x10]; int idx; };
struct G158D_00588DD0 { bool Copy(int v); };
struct G158Map_00588DD0 { G158Ent_00588DD0 *Find(G158Str_00588DD0 *s); };
struct cSC4EffectsCollection_00588DD0 {
    char unknown_0x00[0x24];
    G158Map_00588DD0 map;
    char unknown_0x25[0x38 - 0x24 - 1];
    int *tbl;
    char unknown_0x3c[0x10c - 0x38 - 4];
    G158Str_00588DD0 str;
    bool GetParticleDescription(const char *name, G158D_00588DD0 *use);
};
#pragma code_seg(".text$00588DD0")
bool cSC4EffectsCollection_00588DD0::GetParticleDescription(const char *name, G158D_00588DD0 *use)
{
    unsigned len = strlen(name);
    G158Str_00588DD0 *s = &str;
    G158D_00588DD0 *c_17;
    s->Assign(name, name + len);
    G158Tr_00586AC0((char *)s->x, (char *)str.y, (char *)s->x, G158Lower_009F0543);
    G158Ent_00588DD0 *p = map.Find(s);
    if (p == 0)
    {
        return false;
    }
    {
        c_17 = use;
        if (c_17)
        {
            use->Copy(tbl[p->idx]);
        }
    }
    return true;
}
#pragma code_seg()



