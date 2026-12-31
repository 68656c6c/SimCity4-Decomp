struct T_8eba60_7D0 { int m(); };
struct T_975428_7D0 { int m(); };
void RZSTLFree(void *block);
extern char VT_00aaeef8;
struct M_7D0 { int a; int p; };
struct V_0067D7D0 { int m(int a0); };
#pragma code_seg(".text$0067D7D0")
int V_0067D7D0::m(int a0)
{
    *(int*)this = (int)&VT_00aaeef8;
    M_7D0 *s = (M_7D0*)((char*)this + 20);
    ((T_8eba60_7D0*)s)->m();
    int p = s->p;
    if (p) {
        RZSTLFree((void *)p);
    }
    ((T_975428_7D0*)this)->m();
    if ((a0 & 1)) {
        operator delete((void *)((int)this));
    }
    return (int)this;
}
#pragma code_seg()





