struct G196S_0049A7F0 { void *vp; char *b; char *e; char *c; int rc; };
struct G196W_0049A7F0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual bool Va8(char **a, int *b); virtual void b43(); virtual void b44(); virtual void b45(); virtual void b46(); virtual void b47(); virtual void b48(); virtual void b49(); virtual void b50(); virtual void b51(); virtual void b52(); virtual void b53(); virtual void b54(); virtual void b55(); virtual void b56(); virtual void b57(); virtual void b58(); virtual void b59(); virtual void b60(); virtual void b61(); virtual void b62(); virtual void b63(); virtual void b64(); virtual void b65(); virtual void b66(); virtual void b67(); virtual void b68(); virtual void b69(); virtual void b70(); virtual void b71(); virtual void b72(); virtual void b73(); virtual void b74(); virtual void b75(); virtual void b76(); virtual void b77(); virtual void b78(); virtual void b79(); virtual void b80(); virtual void b81(); virtual void b82(); virtual void b83(); virtual void b84(); virtual void b85(); virtual void b86(); virtual void b87(); virtual void b88(); virtual void b89(); virtual void b90(); virtual void b91(); virtual void b92(); virtual void b93(); virtual void b94(); virtual void b95(); virtual void b96(); virtual void b97(); virtual void b98(); virtual void b99(); virtual void b100(); virtual void b101(); virtual void b102(); virtual void b103(); virtual void b104(); virtual void b105(); virtual void b106(); virtual void b107(); virtual void b108(); virtual void b109(); virtual void b110(); virtual void V1bc(int a, char *p, G196S_0049A7F0 *s); };
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
int __cdecl FUN_0090fcef(const char *s);
extern char DAT_00a80810[];
struct G196C_0049A7F0 { char unknown_0x00[0x12c]; G196W_0049A7F0 *w; int GetSelectedLotConfigurationType(); };
#pragma code_seg(".text$0049A7F0")
int G196C_0049A7F0::GetSelectedLotConfigurationType()
{
    struct F { int o2; char *o1; G196S_0049A7F0 s; } L;
    int r = 0;
    if (w->Va8(&L.o1, &L.o2)) {
        L.s.b = 0; L.s.e = 0; L.s.c = 0;
        char *p = (char *)RZSTLAlloc(8);
        L.s.b = p;
        L.s.e = p;
        L.s.c = p + 8;
        *p = 0;
        L.s.vp = DAT_00a80810;
        L.s.rc = 0;
        w->V1bc(0, (char *)L.o2, &L.s);
        r = FUN_0090fcef(L.s.b);
        L.s.vp = DAT_00a80810;
        if (L.s.b) RZSTLFree(L.s.b);
    }
    return r;
}
#pragma code_seg()




