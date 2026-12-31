__forceinline unsigned G156Len_00588E50(const char *s) { const char *q = s + 1; while (*s++) {} return s - q; }
extern "C" unsigned int __cdecl strlen(const char *);
#pragma intrinsic(strlen)
struct G156V_00588E50 { char *b; char *e; void Assign(const char *a, const char *z); };
struct G156N_00588E50 { char unknown_0x00[0x10]; int idx; };
struct G156H_00588E50 { G156N_00588E50 *Find(G156V_00588E50 *s); };
struct G156D_00588E50 { void Copy(int v); };
void __cdecl F586ac0_156(char *a, char *b, char *c, int d);
struct G156T_00588E50 {
    char unknown_0x00[0x44];
    G156H_00588E50 h;
    char unknown_0x45[0x58 - 0x44 - sizeof(G156H_00588E50)];
    int *arr;
    char pad_0x5c[0x10c - 0x5c];
    G156V_00588E50 v;
    bool GetDynamicParticleDescription(const char *name, G156D_00588E50 *out);
};
#pragma code_seg(".text$00588E50")
bool G156T_00588E50::GetDynamicParticleDescription(const char *name, G156D_00588E50 *out)
{
    int len = strlen(name);
    G156V_00588E50 *s = &v;
    s->Assign(name, name + len);
    F586ac0_156((s->b), v.e, s->b, 0x9f0543);
    G156N_00588E50 *n = h.Find(s);
    if (!n)
    {
        return false;
    }
    if (!out)
    {
        return true;
    }
    out->Copy(arr[n->idx]);
    return true;
}
#pragma code_seg()



