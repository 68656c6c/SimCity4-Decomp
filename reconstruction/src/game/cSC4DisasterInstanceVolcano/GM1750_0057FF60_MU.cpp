void RZSTLFree(void *block);
struct G321V_0057FF60 { int *b; int *e; int *c;
    ~G321V_0057FF60() { if (b) RZSTLFree(b); }
    static void operator delete(void *p) { ::operator delete(p); } };
extern G321V_0057FF60 *G321A_0057FF60; extern G321V_0057FF60 *G321B_0057FF60; extern bool G321F_0057FF60;
#pragma code_seg(".text$0057FF60")
bool __cdecl Fn_0057FF60_0057FF60()
{
    if (G321F_0057FF60) {
        G321F_0057FF60 = false;
        if (G321A_0057FF60) {
            delete G321A_0057FF60;
            G321A_0057FF60 = 0;
        }
        if (G321B_0057FF60) {
            delete G321B_0057FF60;
            G321B_0057FF60 = 0;
        }
    }
    return true;
}
#pragma code_seg()
