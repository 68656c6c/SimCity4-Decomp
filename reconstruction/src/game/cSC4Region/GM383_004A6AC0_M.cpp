void RZSTLFree(void *block);
struct S383o_004A6AC0 { void *vt; char *b, *e, *c; int x; int pad[3]; void Ctor_00603000(); ~S383o_004A6AC0() { vt = (void*)0xa80810; if (b) RZSTLFree(b); } };
int __cdecl CreateRegion_004A67B0(S383o_004A6AC0 *s);
#pragma code_seg(".text$004A6AC0")
int CreateStarterRegion()
{
    S383o_004A6AC0 s;
    s.Ctor_00603000();
    return CreateRegion_004A67B0(&s);
}
#pragma code_seg()

